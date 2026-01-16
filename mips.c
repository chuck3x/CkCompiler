#include "mips.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== 寄存器名称映射 ========== */

const char* getRegisterName(MIPSRegister reg) {
    static const char* regNames[] = {
        "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
        "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
        "$t8", "$t9", "$s0", "$s1", "$s2", "$s3", "$s4", "$s5",
        "$s6", "$s7", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"
    };
    if (reg >= 0 && reg < REG_COUNT) {
        return regNames[reg];
    }
    return "$unknown";
}

/* ========== 寄存器分配器 ========== */

RegisterAllocator* createRegisterAllocator() {
    RegisterAllocator* allocator = (RegisterAllocator*)malloc(sizeof(RegisterAllocator));

    for (int i = 0; i < REG_COUNT; i++) {
        allocator->regUsed[i] = false;
        allocator->regContent[i] = newNoneOperand();
    }

    // 标记特殊寄存器为已使用
    allocator->regUsed[REG_ZERO] = true;
    allocator->regUsed[REG_AT] = true;
    allocator->regUsed[REG_GP] = true;
    allocator->regUsed[REG_SP] = true;
    allocator->regUsed[REG_FP] = true;
    allocator->regUsed[REG_RA] = true;

    allocator->stackSize = 0;

    return allocator;
}

void destroyRegisterAllocator(RegisterAllocator* allocator) {
    if (allocator) free(allocator);
}

MIPSRegister allocateRegister(RegisterAllocator* allocator, Operand op) {
    // 优先使用 $t0-$t9 临时寄存器
    for (int i = REG_T0; i <= REG_T9; i++) {
        if (!allocator->regUsed[i]) {
            allocator->regUsed[i] = true;
            allocator->regContent[i] = op;
            return (MIPSRegister)i;
        }
    }

    // 如果临时寄存器用完，使用 $s0-$s7
    for (int i = REG_S0; i <= REG_S7; i++) {
        if (!allocator->regUsed[i]) {
            allocator->regUsed[i] = true;
            allocator->regContent[i] = op;
            return (MIPSRegister)i;
        }
    }

    // 简化处理：如果寄存器用完，返回 $t0（会覆盖）
    return REG_T0;
}

void freeRegister(RegisterAllocator* allocator, MIPSRegister reg) {
    if (reg >= REG_T0 && reg <= REG_S7) {
        allocator->regUsed[reg] = false;
        allocator->regContent[reg] = newNoneOperand();
    }
}

/* ========== MIPS代码生成上下文 ========== */

MIPSContext* createMIPSContext(FILE* output, bool showMIPS) {
    MIPSContext* ctx = (MIPSContext*)malloc(sizeof(MIPSContext));
    ctx->output = output;
    ctx->allocator = createRegisterAllocator();
    ctx->showMIPS = showMIPS;
    return ctx;
}

void destroyMIPSContext(MIPSContext* ctx) {
    if (!ctx) return;
    destroyRegisterAllocator(ctx->allocator);
    free(ctx);
}

/* ========== MIPS指令发射 ========== */

void emitMIPSComment(MIPSContext* ctx, const char* comment) {
    fprintf(ctx->output, "    # %s\n", comment);
}

void emitMIPSLabel(MIPSContext* ctx, const char* label) {
    fprintf(ctx->output, "%s:\n", label);
}

void emitMIPSDirective(MIPSContext* ctx, const char* directive) {
    fprintf(ctx->output, "    %s\n", directive);
}

void emitMIPSInstruction(MIPSContext* ctx, const char* op, const char* args) {
    fprintf(ctx->output, "    %-8s %s\n", op, args);
}

/* ========== 操作数到字符串转换 ========== */

static void operandToMIPSString(Operand op, char* buffer, size_t size, RegisterAllocator* allocator) {
    switch (op.type) {
        case OP_TEMP:
            // 临时变量映射到寄存器
            snprintf(buffer, size, "$t%d", (op.u.tempNo % 10));
            break;
        case OP_VAR:
            // 变量使用全局标签
            snprintf(buffer, size, "var_%s", op.u.varName);
            break;
        case OP_CONST_INT:
            snprintf(buffer, size, "%d", op.u.intVal);
            break;
        case OP_CONST_FLOAT:
            snprintf(buffer, size, "%f", op.u.floatVal);
            break;
        case OP_CONST_CHAR:
            snprintf(buffer, size, "%d", (int)op.u.charVal);
            break;
        case OP_LABEL:
            snprintf(buffer, size, "L%d", op.u.labelNo);
            break;
        case OP_FUNC:
            snprintf(buffer, size, "%s", op.u.funcName);
            break;
        default:
            buffer[0] = '\0';
            break;
    }
}

/* ========== 单条指令生成 ========== */

void generateMIPSInstruction(IRCode* ir, MIPSContext* ctx) {
    char resultStr[128], arg1Str[128], arg2Str[128];
    char instruction[256];

    operandToMIPSString(ir->result, resultStr, sizeof(resultStr), ctx->allocator);
    operandToMIPSString(ir->arg1, arg1Str, sizeof(arg1Str), ctx->allocator);
    operandToMIPSString(ir->arg2, arg2Str, sizeof(arg2Str), ctx->allocator);

    switch (ir->op) {
        case IR_LABEL:
            emitMIPSLabel(ctx, resultStr);
            break;

        case IR_ASSIGN:
            if (ir->arg1.type == OP_CONST_INT || ir->arg1.type == OP_CONST_CHAR) {
                snprintf(instruction, sizeof(instruction), "%s, %s", resultStr, arg1Str);
                emitMIPSInstruction(ctx, "li", instruction);
            } else {
                // 从内存加载或寄存器移动
                if (ir->arg1.type == OP_VAR) {
                    snprintf(instruction, sizeof(instruction), "%s, %s", resultStr, arg1Str);
                    emitMIPSInstruction(ctx, "lw", instruction);
                } else {
                    snprintf(instruction, sizeof(instruction), "%s, %s", resultStr, arg1Str);
                    emitMIPSInstruction(ctx, "move", instruction);
                }
            }
            // 如果result是变量，存储到内存
            if (ir->result.type == OP_VAR) {
                snprintf(instruction, sizeof(instruction), "$t0, %s", resultStr);
                emitMIPSInstruction(ctx, "sw", instruction);
            }
            break;

        case IR_LOAD_IMM:
            snprintf(instruction, sizeof(instruction), "%s, %s", resultStr, arg1Str);
            emitMIPSInstruction(ctx, "li", instruction);
            break;

        case IR_ADD:
            if (ir->arg2.type == OP_CONST_INT) {
                snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                        resultStr, arg1Str, arg2Str);
                emitMIPSInstruction(ctx, "addi", instruction);
            } else {
                snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                        resultStr, arg1Str, arg2Str);
                emitMIPSInstruction(ctx, "add", instruction);
            }
            break;

        case IR_SUB:
            if (ir->arg2.type == OP_CONST_INT) {
                snprintf(instruction, sizeof(instruction), "%s, %s, -%s",
                        resultStr, arg1Str, arg2Str);
                emitMIPSInstruction(ctx, "addi", instruction);
            } else {
                snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                        resultStr, arg1Str, arg2Str);
                emitMIPSInstruction(ctx, "sub", instruction);
            }
            break;

        case IR_MUL:
            snprintf(instruction, sizeof(instruction), "%s, %s", arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "mult", instruction);
            snprintf(instruction, sizeof(instruction), "%s", resultStr);
            emitMIPSInstruction(ctx, "mflo", instruction);
            break;

        case IR_DIV:
            snprintf(instruction, sizeof(instruction), "%s, %s", arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "div", instruction);
            snprintf(instruction, sizeof(instruction), "%s", resultStr);
            emitMIPSInstruction(ctx, "mflo", instruction);
            break;

        case IR_NEG:
            snprintf(instruction, sizeof(instruction), "%s, %s", resultStr, arg1Str);
            emitMIPSInstruction(ctx, "neg", instruction);
            break;

        case IR_LT:
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "slt", instruction);
            break;

        case IR_GT:
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg2Str, arg1Str);
            emitMIPSInstruction(ctx, "slt", instruction);
            break;

        case IR_LE:
            // a <= b  =>  !(a > b)  =>  !(b < a)
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg2Str, arg1Str);
            emitMIPSInstruction(ctx, "slt", instruction);
            snprintf(instruction, sizeof(instruction), "%s, %s, 1",
                    resultStr, resultStr);
            emitMIPSInstruction(ctx, "xori", instruction);
            break;

        case IR_GE:
            // a >= b  =>  !(a < b)
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "slt", instruction);
            snprintf(instruction, sizeof(instruction), "%s, %s, 1",
                    resultStr, resultStr);
            emitMIPSInstruction(ctx, "xori", instruction);
            break;

        case IR_EQ:
            // a == b  =>  (a - b) == 0
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "sub", instruction);
            snprintf(instruction, sizeof(instruction), "%s, %s, 1",
                    resultStr, resultStr);
            emitMIPSInstruction(ctx, "sltu", instruction);
            break;

        case IR_NE:
            // a != b  =>  !((a - b) == 0)
            snprintf(instruction, sizeof(instruction), "%s, %s, %s",
                    resultStr, arg1Str, arg2Str);
            emitMIPSInstruction(ctx, "sub", instruction);
            snprintf(instruction, sizeof(instruction), "%s, $zero, %s",
                    resultStr, resultStr);
            emitMIPSInstruction(ctx, "sltu", instruction);
            break;

        case IR_GOTO:
            snprintf(instruction, sizeof(instruction), "%s", resultStr);
            emitMIPSInstruction(ctx, "j", instruction);
            break;

        case IR_IF_FALSE:
            snprintf(instruction, sizeof(instruction), "%s, %s",
                    arg1Str, resultStr);
            emitMIPSInstruction(ctx, "beqz", instruction);
            break;

        case IR_IF_TRUE:
            snprintf(instruction, sizeof(instruction), "%s, %s",
                    arg1Str, resultStr);
            emitMIPSInstruction(ctx, "bnez", instruction);
            break;

        case IR_ARRAY_READ:
            // result = arg1[arg2]
            emitMIPSComment(ctx, "Array read");
            // 计算地址: addr = base + index * 4
            snprintf(instruction, sizeof(instruction), "$t8, %s, 2", arg2Str);
            emitMIPSInstruction(ctx, "sll", instruction);  // index * 4
            snprintf(instruction, sizeof(instruction), "$t8, %s, $t8", arg1Str);
            emitMIPSInstruction(ctx, "add", instruction);  // base + offset
            snprintf(instruction, sizeof(instruction), "%s, 0($t8)", resultStr);
            emitMIPSInstruction(ctx, "lw", instruction);   // load
            break;

        case IR_ARRAY_WRITE:
            // arg1[arg2] = arg3 (result=arg1, arg1=index, arg2=value)
            emitMIPSComment(ctx, "Array write");
            snprintf(instruction, sizeof(instruction), "$t8, %s, 2", arg1Str);
            emitMIPSInstruction(ctx, "sll", instruction);
            snprintf(instruction, sizeof(instruction), "$t8, %s, $t8", resultStr);
            emitMIPSInstruction(ctx, "add", instruction);
            snprintf(instruction, sizeof(instruction), "%s, 0($t8)", arg2Str);
            emitMIPSInstruction(ctx, "sw", instruction);
            break;

        case IR_FUNC_BEGIN:
            emitMIPSLabel(ctx, resultStr);
            emitMIPSComment(ctx, "Function prologue");
            emitMIPSInstruction(ctx, "addiu", "$sp, $sp, -32");
            emitMIPSInstruction(ctx, "sw", "$ra, 28($sp)");
            emitMIPSInstruction(ctx, "sw", "$fp, 24($sp)");
            emitMIPSInstruction(ctx, "move", "$fp, $sp");
            break;

        case IR_FUNC_END:
            emitMIPSComment(ctx, "Function epilogue");
            emitMIPSInstruction(ctx, "lw", "$ra, 28($sp)");
            emitMIPSInstruction(ctx, "lw", "$fp, 24($sp)");
            emitMIPSInstruction(ctx, "addiu", "$sp, $sp, 32");
            emitMIPSInstruction(ctx, "jr", "$ra");
            break;

        case IR_RETURN:
            if (ir->result.type != OP_NONE) {
                snprintf(instruction, sizeof(instruction), "$v0, %s", resultStr);
                emitMIPSInstruction(ctx, "move", instruction);
            }
            break;

        default:
            break;
    }
}

/* ========== MIPS代码生成主函数 ========== */

void generateMIPSCode(IRContext* irCtx, MIPSContext* mipsCtx) {
    if (!irCtx || !mipsCtx) return;

    printf("\n========== Starting MIPS Code Generation ==========\n");

    // 输出文件头部
    fprintf(mipsCtx->output, "# MIPS Assembly Code\n");
    fprintf(mipsCtx->output, "# Generated by CkCompiler\n\n");

    // 数据段
    fprintf(mipsCtx->output, ".data\n");
    emitMIPSComment(mipsCtx, "Global variables and arrays will be here");
    fprintf(mipsCtx->output, "\n");

    // 代码段
    fprintf(mipsCtx->output, ".text\n");
    fprintf(mipsCtx->output, ".globl main\n\n");

    // 遍历中间代码生成MIPS指令
    IRCode* current = irCtx->code->head;
    while (current) {
        generateMIPSInstruction(current, mipsCtx);
        current = current->next;
    }

    // 添加程序结束代码（syscall exit）
    fprintf(mipsCtx->output, "\n");
    emitMIPSComment(mipsCtx, "Program exit");
    emitMIPSInstruction(mipsCtx, "li", "$v0, 10");
    emitMIPSInstruction(mipsCtx, "syscall", "");

    printf("MIPS Code Generation Complete.\n");
    printf("========== MIPS Code Generation Finished ==========\n\n");
}
