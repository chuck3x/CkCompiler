#include "ircode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== 操作数创建函数 ========== */

Operand newTempOperand(int tempNo) {
    Operand op;
    op.type = OP_TEMP;
    op.u.tempNo = tempNo;
    return op;
}

Operand newVarOperand(const char* varName) {
    Operand op;
    op.type = OP_VAR;
    op.u.varName = strdup(varName);
    return op;
}

Operand newConstIntOperand(int val) {
    Operand op;
    op.type = OP_CONST_INT;
    op.u.intVal = val;
    return op;
}

Operand newConstFloatOperand(float val) {
    Operand op;
    op.type = OP_CONST_FLOAT;
    op.u.floatVal = val;
    return op;
}

Operand newConstCharOperand(char val) {
    Operand op;
    op.type = OP_CONST_CHAR;
    op.u.charVal = val;
    return op;
}

Operand newLabelOperand(int labelNo) {
    Operand op;
    op.type = OP_LABEL;
    op.u.labelNo = labelNo;
    return op;
}

Operand newFuncOperand(const char* funcName) {
    Operand op;
    op.type = OP_FUNC;
    op.u.funcName = strdup(funcName);
    return op;
}

Operand newNoneOperand() {
    Operand op;
    op.type = OP_NONE;
    return op;
}

/* ========== 中间代码管理函数 ========== */

IRContext* createIRContext(bool showIR) {
    IRContext* ctx = (IRContext*)malloc(sizeof(IRContext));
    ctx->code = createIRList();
    ctx->tempCount = 0;
    ctx->labelCount = 0;
    ctx->showIR = showIR;
    return ctx;
}

void destroyIRContext(IRContext* ctx) {
    if (!ctx) return;
    destroyIRList(ctx->code);
    free(ctx);
}

IRList* createIRList() {
    IRList* list = (IRList*)malloc(sizeof(IRList));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroyIRList(IRList* list) {
    if (!list) return;

    IRCode* current = list->head;
    while (current) {
        IRCode* next = current->next;
        // 释放字符串类型的操作数
        if (current->result.type == OP_VAR && current->result.u.varName)
            free(current->result.u.varName);
        if (current->arg1.type == OP_VAR && current->arg1.u.varName)
            free(current->arg1.u.varName);
        if (current->arg2.type == OP_VAR && current->arg2.u.varName)
            free(current->arg2.u.varName);
        if (current->result.type == OP_FUNC && current->result.u.funcName)
            free(current->result.u.funcName);
        if (current->arg1.type == OP_FUNC && current->arg1.u.funcName)
            free(current->arg1.u.funcName);
        free(current);
        current = next;
    }
    free(list);
}

/* ========== 指令生成函数 ========== */

IRCode* newIRCode(IROpCode op, Operand result, Operand arg1, Operand arg2, int line) {
    IRCode* code = (IRCode*)malloc(sizeof(IRCode));
    code->op = op;
    code->result = result;
    code->arg1 = arg1;
    code->arg2 = arg2;
    code->next = NULL;
    code->line = line;
    return code;
}

void appendIRCode(IRList* list, IRCode* code) {
    if (!list || !code) return;

    if (list->tail == NULL) {
        list->head = list->tail = code;
    } else {
        list->tail->next = code;
        list->tail = code;
    }
    list->size++;
}

void emitIRCode(IRContext* ctx, IROpCode op, Operand result, Operand arg1, Operand arg2, int line) {
    IRCode* code = newIRCode(op, result, arg1, arg2, line);
    appendIRCode(ctx->code, code);
}

/* ========== 临时变量和标签生成 ========== */

int newTemp(IRContext* ctx) {
    return ctx->tempCount++;
}

int newLabel(IRContext* ctx) {
    return ctx->labelCount++;
}

/* ========== 中间代码显示 ========== */

void printOperand(Operand op) {
    switch (op.type) {
        case OP_TEMP:
            printf("t%d", op.u.tempNo);
            break;
        case OP_VAR:
            printf("%s", op.u.varName);
            break;
        case OP_CONST_INT:
            printf("#%d", op.u.intVal);
            break;
        case OP_CONST_FLOAT:
            printf("#%f", op.u.floatVal);
            break;
        case OP_CONST_CHAR:
            printf("#'%c'", op.u.charVal);
            break;
        case OP_LABEL:
            printf("L%d", op.u.labelNo);
            break;
        case OP_FUNC:
            printf("%s", op.u.funcName);
            break;
        case OP_NONE:
            break;
    }
}

const char* irOpCodeToString(IROpCode op) {
    switch (op) {
        case IR_ADD: return "ADD";
        case IR_SUB: return "SUB";
        case IR_MUL: return "MUL";
        case IR_DIV: return "DIV";
        case IR_NEG: return "NEG";
        case IR_NOT: return "NOT";
        case IR_LT: return "LT";
        case IR_GT: return "GT";
        case IR_LE: return "LE";
        case IR_GE: return "GE";
        case IR_EQ: return "EQ";
        case IR_NE: return "NE";
        case IR_ASSIGN: return "ASSIGN";
        case IR_LOAD_IMM: return "LOAD_IMM";
        case IR_ARRAY_READ: return "ARRAY_READ";
        case IR_ARRAY_WRITE: return "ARRAY_WRITE";
        case IR_ADDR: return "ADDR";
        case IR_LABEL: return "LABEL";
        case IR_GOTO: return "GOTO";
        case IR_IF_FALSE: return "IF_FALSE";
        case IR_IF_TRUE: return "IF_TRUE";
        case IR_FUNC_BEGIN: return "FUNC_BEGIN";
        case IR_FUNC_END: return "FUNC_END";
        case IR_RETURN: return "RETURN";
        case IR_PARAM: return "PARAM";
        case IR_CALL: return "CALL";
        case IR_NOP: return "NOP";
        default: return "UNKNOWN";
    }
}

void displayIRCode(IRContext* ctx) {
    if (!ctx || !ctx->code) return;

    printf("\n========== Intermediate Code (Three-Address Code) ==========\n");
    printf("Total instructions: %d\n\n", ctx->code->size);

    IRCode* current = ctx->code->head;
    int lineNum = 1;

    while (current) {
        printf("%4d: ", lineNum++);

        switch (current->op) {
            case IR_LABEL:
                printOperand(current->result);
                printf(":");
                break;

            case IR_ASSIGN:
                printOperand(current->result);
                printf(" := ");
                printOperand(current->arg1);
                break;

            case IR_LOAD_IMM:
                printOperand(current->result);
                printf(" := ");
                printOperand(current->arg1);
                break;

            case IR_ADD:
            case IR_SUB:
            case IR_MUL:
            case IR_DIV:
            case IR_LT:
            case IR_GT:
            case IR_LE:
            case IR_GE:
            case IR_EQ:
            case IR_NE:
                printOperand(current->result);
                printf(" := ");
                printOperand(current->arg1);
                printf(" %s ", irOpCodeToString(current->op));
                printOperand(current->arg2);
                break;

            case IR_NEG:
            case IR_NOT:
                printOperand(current->result);
                printf(" := %s ", irOpCodeToString(current->op));
                printOperand(current->arg1);
                break;

            case IR_GOTO:
                printf("GOTO ");
                printOperand(current->result);
                break;

            case IR_IF_FALSE:
                printf("IF FALSE ");
                printOperand(current->arg1);
                printf(" GOTO ");
                printOperand(current->result);
                break;

            case IR_IF_TRUE:
                printf("IF TRUE ");
                printOperand(current->arg1);
                printf(" GOTO ");
                printOperand(current->result);
                break;

            case IR_ARRAY_READ:
                printOperand(current->result);
                printf(" := ");
                printOperand(current->arg1);
                printf("[");
                printOperand(current->arg2);
                printf("]");
                break;

            case IR_ARRAY_WRITE:
                printOperand(current->result);
                printf("[");
                printOperand(current->arg1);
                printf("] := ");
                printOperand(current->arg2);
                break;

            case IR_FUNC_BEGIN:
                printf("FUNCTION ");
                printOperand(current->result);
                printf(" :");
                break;

            case IR_FUNC_END:
                printf("END FUNCTION ");
                printOperand(current->result);
                break;

            case IR_RETURN:
                printf("RETURN ");
                if (current->result.type != OP_NONE) {
                    printOperand(current->result);
                }
                break;

            case IR_PARAM:
                printf("PARAM ");
                printOperand(current->result);
                break;

            case IR_CALL:
                if (current->result.type != OP_NONE) {
                    printOperand(current->result);
                    printf(" := ");
                }
                printf("CALL ");
                printOperand(current->arg1);
                break;

            default:
                printf("%s", irOpCodeToString(current->op));
                break;
        }

        printf("\n");
        current = current->next;
    }

    printf("============================================================\n\n");
}

/* ========== 前向声明 ========== */
static void generateIRDeclarationList(AstNode* node, IRContext* ctx);

/* ========== 表达式代码生成 ========== */

Operand generateIRExpression(AstNode* node, IRContext* ctx) {
    if (!node) return newNoneOperand();

    Operand result;
    int tempResult;

    switch (node->type) {
        case NODE_INT_LITERAL:
            return newConstIntOperand(atoi(node->value));

        case NODE_FLOAT_LITERAL:
            return newConstFloatOperand(atof(node->value));

        case NODE_CHAR_LITERAL: {
            char val;
            if (node->value[1] == '\\') {
                switch (node->value[2]) {
                    case 'n': val = '\n'; break;
                    case 't': val = '\t'; break;
                    case '\\': val = '\\'; break;
                    case '\'': val = '\''; break;
                    default: val = node->value[2]; break;
                }
            } else {
                val = node->value[1];
            }
            return newConstCharOperand(val);
        }

        case NODE_ID:
            return newVarOperand(node->value);

        case NODE_ADD:
        case NODE_SUB:
        case NODE_MUL:
        case NODE_DIV:
        case NODE_LT:
        case NODE_GT:
        case NODE_LE:
        case NODE_GE:
        case NODE_EQ:
        case NODE_NEQ: {
            Operand arg1 = generateIRExpression(node->child, ctx);
            Operand arg2 = generateIRExpression(node->child->sibling, ctx);
            tempResult = newTemp(ctx);
            result = newTempOperand(tempResult);

            IROpCode op;
            switch (node->type) {
                case NODE_ADD: op = IR_ADD; break;
                case NODE_SUB: op = IR_SUB; break;
                case NODE_MUL: op = IR_MUL; break;
                case NODE_DIV: op = IR_DIV; break;
                case NODE_LT: op = IR_LT; break;
                case NODE_GT: op = IR_GT; break;
                case NODE_LE: op = IR_LE; break;
                case NODE_GE: op = IR_GE; break;
                case NODE_EQ: op = IR_EQ; break;
                case NODE_NEQ: op = IR_NE; break;
                default: op = IR_NOP; break;
            }

            emitIRCode(ctx, op, result, arg1, arg2, node->line);
            return result;
        }

        case NODE_UMINUS: {
            Operand arg = generateIRExpression(node->child, ctx);
            tempResult = newTemp(ctx);
            result = newTempOperand(tempResult);
            emitIRCode(ctx, IR_NEG, result, arg, newNoneOperand(), node->line);
            return result;
        }

        case NODE_NOT: {
            Operand arg = generateIRExpression(node->child, ctx);
            tempResult = newTemp(ctx);
            result = newTempOperand(tempResult);
            emitIRCode(ctx, IR_NOT, result, arg, newNoneOperand(), node->line);
            return result;
        }

        case NODE_PRE_INC:
        case NODE_POST_INC: {
            Operand var = generateIRExpression(node->child, ctx);
            Operand one = newConstIntOperand(1);
            tempResult = newTemp(ctx);
            Operand temp = newTempOperand(tempResult);

            // temp = var + 1
            emitIRCode(ctx, IR_ADD, temp, var, one, node->line);
            // var = temp
            emitIRCode(ctx, IR_ASSIGN, var, temp, newNoneOperand(), node->line);

            // 前缀返回新值，后缀返回旧值
            if (node->type == NODE_PRE_INC) {
                return temp;
            } else {
                // 需要另一个临时变量保存旧值
                int oldTemp = newTemp(ctx);
                Operand oldVal = newTempOperand(oldTemp);
                emitIRCode(ctx, IR_SUB, oldVal, temp, one, node->line);
                return oldVal;
            }
        }

        case NODE_PRE_DEC:
        case NODE_POST_DEC: {
            Operand var = generateIRExpression(node->child, ctx);
            Operand one = newConstIntOperand(1);
            tempResult = newTemp(ctx);
            Operand temp = newTempOperand(tempResult);

            // temp = var - 1
            emitIRCode(ctx, IR_SUB, temp, var, one, node->line);
            // var = temp
            emitIRCode(ctx, IR_ASSIGN, var, temp, newNoneOperand(), node->line);

            if (node->type == NODE_PRE_DEC) {
                return temp;
            } else {
                int oldTemp = newTemp(ctx);
                Operand oldVal = newTempOperand(oldTemp);
                emitIRCode(ctx, IR_ADD, oldVal, temp, one, node->line);
                return oldVal;
            }
        }

        case NODE_ARRAY_ACCESS: {
            AstNode* arrNode = node->child;
            AstNode* indexNode = arrNode->sibling;

            Operand arrOp = generateIRExpression(arrNode, ctx);
            Operand indexOp = generateIRExpression(indexNode, ctx);

            tempResult = newTemp(ctx);
            result = newTempOperand(tempResult);

            emitIRCode(ctx, IR_ARRAY_READ, result, arrOp, indexOp, node->line);
            return result;
        }

        default:
            return newNoneOperand();
    }
}

/* ========== 语句代码生成 ========== */

void generateIRStatement(AstNode* node, IRContext* ctx) {
    if (!node) return;

    switch (node->type) {
        case NODE_ASSIGN_STMT: {
            AstNode* lvalue = node->child;
            AstNode* rvalue = lvalue->sibling;

            if (lvalue->type == NODE_ARRAY_ACCESS) {
                // 数组赋值: arr[index] = value
                AstNode* arrNode = lvalue->child;
                AstNode* indexNode = arrNode->sibling;

                Operand arrOp = generateIRExpression(arrNode, ctx);
                Operand indexOp = generateIRExpression(indexNode, ctx);
                Operand valueOp = generateIRExpression(rvalue, ctx);

                emitIRCode(ctx, IR_ARRAY_WRITE, arrOp, indexOp, valueOp, node->line);
            } else {
                // 普通赋值
                Operand lvalOp = generateIRExpression(lvalue, ctx);
                Operand rvalOp = generateIRExpression(rvalue, ctx);
                emitIRCode(ctx, IR_ASSIGN, lvalOp, rvalOp, newNoneOperand(), node->line);
            }
            break;
        }

        case NODE_ADD_ASSIGN:
        case NODE_SUB_ASSIGN:
        case NODE_MUL_ASSIGN:
        case NODE_DIV_ASSIGN: {
            AstNode* lvalue = node->child;
            AstNode* rvalue = lvalue->sibling;

            Operand lvalOp = generateIRExpression(lvalue, ctx);
            Operand rvalOp = generateIRExpression(rvalue, ctx);

            int tempResult = newTemp(ctx);
            Operand temp = newTempOperand(tempResult);

            IROpCode op;
            switch (node->type) {
                case NODE_ADD_ASSIGN: op = IR_ADD; break;
                case NODE_SUB_ASSIGN: op = IR_SUB; break;
                case NODE_MUL_ASSIGN: op = IR_MUL; break;
                case NODE_DIV_ASSIGN: op = IR_DIV; break;
                default: op = IR_NOP; break;
            }

            emitIRCode(ctx, op, temp, lvalOp, rvalOp, node->line);
            emitIRCode(ctx, IR_ASSIGN, lvalOp, temp, newNoneOperand(), node->line);
            break;
        }

        case NODE_IF_STMT: {
            AstNode* condition = node->child;
            AstNode* thenStmt = condition->sibling;
            AstNode* elseStmt = thenStmt ? thenStmt->sibling : NULL;

            Operand condOp = generateIRExpression(condition, ctx);

            int labelFalse = newLabel(ctx);
            int labelEnd = newLabel(ctx);

            if (elseStmt) {
                // if (cond) then_stmt else else_stmt
                emitIRCode(ctx, IR_IF_FALSE, newLabelOperand(labelFalse), condOp, newNoneOperand(), node->line);
                generateIRStatement(thenStmt, ctx);
                emitIRCode(ctx, IR_GOTO, newLabelOperand(labelEnd), newNoneOperand(), newNoneOperand(), node->line);
                emitIRCode(ctx, IR_LABEL, newLabelOperand(labelFalse), newNoneOperand(), newNoneOperand(), node->line);
                generateIRStatement(elseStmt, ctx);
                emitIRCode(ctx, IR_LABEL, newLabelOperand(labelEnd), newNoneOperand(), newNoneOperand(), node->line);
            } else {
                // if (cond) then_stmt
                emitIRCode(ctx, IR_IF_FALSE, newLabelOperand(labelFalse), condOp, newNoneOperand(), node->line);
                generateIRStatement(thenStmt, ctx);
                emitIRCode(ctx, IR_LABEL, newLabelOperand(labelFalse), newNoneOperand(), newNoneOperand(), node->line);
            }
            break;
        }

        case NODE_WHILE_STMT: {
            AstNode* condition = node->child;
            AstNode* body = condition->sibling;

            int labelStart = newLabel(ctx);
            int labelEnd = newLabel(ctx);

            emitIRCode(ctx, IR_LABEL, newLabelOperand(labelStart), newNoneOperand(), newNoneOperand(), node->line);
            Operand condOp = generateIRExpression(condition, ctx);
            emitIRCode(ctx, IR_IF_FALSE, newLabelOperand(labelEnd), condOp, newNoneOperand(), node->line);
            generateIRStatement(body, ctx);
            emitIRCode(ctx, IR_GOTO, newLabelOperand(labelStart), newNoneOperand(), newNoneOperand(), node->line);
            emitIRCode(ctx, IR_LABEL, newLabelOperand(labelEnd), newNoneOperand(), newNoneOperand(), node->line);
            break;
        }

        case NODE_FOR_STMT: {
            AstNode* init = node->child;
            AstNode* condition = init ? init->sibling : NULL;
            AstNode* update = condition ? condition->sibling : NULL;
            AstNode* body = update ? update->sibling : NULL;

            if (init) generateIRStatement(init, ctx);

            int labelStart = newLabel(ctx);
            int labelEnd = newLabel(ctx);

            emitIRCode(ctx, IR_LABEL, newLabelOperand(labelStart), newNoneOperand(), newNoneOperand(), node->line);

            if (condition) {
                Operand condOp = generateIRExpression(condition, ctx);
                emitIRCode(ctx, IR_IF_FALSE, newLabelOperand(labelEnd), condOp, newNoneOperand(), node->line);
            }

            if (body) generateIRStatement(body, ctx);
            if (update) {
                if (update->type == NODE_ASSIGN_STMT ||
                    update->type == NODE_ADD_ASSIGN ||
                    update->type == NODE_SUB_ASSIGN ||
                    update->type == NODE_MUL_ASSIGN ||
                    update->type == NODE_DIV_ASSIGN) {
                    generateIRStatement(update, ctx);
                } else {
                    generateIRExpression(update, ctx);
                }
            }

            emitIRCode(ctx, IR_GOTO, newLabelOperand(labelStart), newNoneOperand(), newNoneOperand(), node->line);
            emitIRCode(ctx, IR_LABEL, newLabelOperand(labelEnd), newNoneOperand(), newNoneOperand(), node->line);
            break;
        }

        case NODE_BREAK:
            // 简化处理：break需要跳转到最近的循环结束标签（这里先不处理）
            emitIRCode(ctx, IR_NOP, newNoneOperand(), newNoneOperand(), newNoneOperand(), node->line);
            break;

        case NODE_CONTINUE:
            // 简化处理：continue需要跳转到最近的循环开始标签（这里先不处理）
            emitIRCode(ctx, IR_NOP, newNoneOperand(), newNoneOperand(), newNoneOperand(), node->line);
            break;

        case NODE_BLOCK: {
            AstNode* stmtList = node->child;
            if (stmtList) generateIRStatement(stmtList, ctx);
            break;
        }

        case NODE_STATEMENT_LIST: {
            AstNode* stmt = node->child;
            while (stmt) {
                generateIRStatement(stmt, ctx);
                stmt = stmt->sibling;
            }
            break;
        }

        case NODE_DECLARATION_LIST:
            generateIRDeclarationList(node, ctx);
            break;

        default:
            // 表达式语句
            generateIRExpression(node, ctx);
            break;
    }
}

/* ========== 声明代码生成 ========== */

static void generateIRDeclarationList(AstNode* node, IRContext* ctx) {
    if (!node || node->type != NODE_DECLARATION_LIST) return;

    AstNode* decl = node->child;
    while (decl) {
        if (decl->type == NODE_VAR_DECL) {
            // 变量声明：不需要生成代码（已在符号表中处理）
        } else if (decl->type == NODE_ARRAY_DECL) {
            // 数组声明：不需要生成代码
        }
        decl = decl->sibling;
    }
}

/* ========== 程序代码生成入口 ========== */

void generateIRProgram(AstNode* root, IRContext* ctx) {
    if (!root || !ctx) return;

    printf("\n========== Starting IR Code Generation ==========\n");

    AstNode* node = (root->type == NODE_PROGRAM) ? root->child : root;

    while (node) {
        if (node->type == NODE_FUNC_DECL) {
            // 函数定义
            AstNode* returnType = node->child;
            AstNode* funcName = returnType->sibling;
            AstNode* funcBody = funcName->sibling;

            printf("Generating IR for function: %s\n", funcName->value);

            emitIRCode(ctx, IR_FUNC_BEGIN, newFuncOperand(funcName->value),
                      newNoneOperand(), newNoneOperand(), node->line);

            if (funcBody) {
                generateIRStatement(funcBody, ctx);
            }

            emitIRCode(ctx, IR_FUNC_END, newFuncOperand(funcName->value),
                      newNoneOperand(), newNoneOperand(), node->line);
        } else if (node->type == NODE_DECLARATION_LIST) {
            // 全局声明
            generateIRDeclarationList(node, ctx);
        } else {
            // 其他语句
            generateIRStatement(node, ctx);
        }

        node = node->sibling;
    }

    printf("IR Code Generation Complete.\n");
    printf("Generated %d instructions, using %d temporaries.\n",
           ctx->code->size, ctx->tempCount);

    if (ctx->showIR) {
        displayIRCode(ctx);
    }
}

/* ========== 代码优化 ========== */

/* 常量折叠优化 */
void constantFolding(IRList* list) {
    if (!list) return;

    IRCode* ir = list->head;
    while (ir) {
        // 优化算术运算
        if ((ir->op == IR_ADD || ir->op == IR_SUB || ir->op == IR_MUL || ir->op == IR_DIV) &&
            ir->arg1.type == OP_CONST_INT && ir->arg2.type == OP_CONST_INT) {
            
            int val1 = ir->arg1.u.intVal;
            int val2 = ir->arg2.u.intVal;
            int result = 0;

            switch (ir->op) {
                case IR_ADD: result = val1 + val2; break;
                case IR_SUB: result = val1 - val2; break;
                case IR_MUL: result = val1 * val2; break;
                case IR_DIV:
                    if (val2 != 0) result = val1 / val2;
                    else { ir = ir->next; continue; }
                    break;
                default: break;
            }

            // 转换为加载立即数指令
            ir->op = IR_LOAD_IMM;
            ir->arg1.type = OP_CONST_INT;
            ir->arg1.u.intVal = result;
            ir->arg2.type = OP_NONE;
        }

        // 优化关系运算
        if ((ir->op == IR_LT || ir->op == IR_GT || ir->op == IR_LE ||
             ir->op == IR_GE || ir->op == IR_EQ || ir->op == IR_NE) &&
            ir->arg1.type == OP_CONST_INT && ir->arg2.type == OP_CONST_INT) {
            
            int val1 = ir->arg1.u.intVal;
            int val2 = ir->arg2.u.intVal;
            int result = 0;

            switch (ir->op) {
                case IR_LT: result = (val1 < val2); break;
                case IR_GT: result = (val1 > val2); break;
                case IR_LE: result = (val1 <= val2); break;
                case IR_GE: result = (val1 >= val2); break;
                case IR_EQ: result = (val1 == val2); break;
                case IR_NE: result = (val1 != val2); break;
                default: break;
            }

            ir->op = IR_LOAD_IMM;
            ir->arg1.type = OP_CONST_INT;
            ir->arg1.u.intVal = result;
            ir->arg2.type = OP_NONE;
        }

        // 优化代数恒等式
        // x + 0 = x, x - 0 = x
        if ((ir->op == IR_ADD || ir->op == IR_SUB) &&
            ir->arg2.type == OP_CONST_INT && ir->arg2.u.intVal == 0) {
            ir->op = IR_ASSIGN;
            ir->arg2.type = OP_NONE;
        }

        // x * 1 = x, x / 1 = x
        if ((ir->op == IR_MUL || ir->op == IR_DIV) &&
            ir->arg2.type == OP_CONST_INT && ir->arg2.u.intVal == 1) {
            ir->op = IR_ASSIGN;
            ir->arg2.type = OP_NONE;
        }

        // x * 0 = 0
        if (ir->op == IR_MUL &&
            ir->arg2.type == OP_CONST_INT && ir->arg2.u.intVal == 0) {
            ir->op = IR_LOAD_IMM;
            ir->arg1.type = OP_CONST_INT;
            ir->arg1.u.intVal = 0;
            ir->arg2.type = OP_NONE;
        }

        ir = ir->next;
    }
}

/* 死代码消除 */
void deadCodeElimination(IRList* list) {
    if (!list) return;

    IRCode* ir = list->head;
    IRCode* prev = NULL;

    while (ir) {
        bool isDead = false;

        // 消除NOP指令
        if (ir->op == IR_NOP) {
            isDead = true;
        }

        // 消除未使用的赋值（简化版本：只检测连续的赋值）
        if (ir->op == IR_ASSIGN && ir->next &&
            ir->next->op == IR_ASSIGN &&
            ir->result.type == OP_TEMP && ir->next->result.type == OP_TEMP &&
            ir->result.u.tempNo == ir->next->result.u.tempNo) {
            isDead = true;
        }

        if (isDead) {
            // 删除这条指令
            if (prev) {
                prev->next = ir->next;
            } else {
                list->head = ir->next;
            }
            
            if (ir == list->tail) {
                list->tail = prev;
            }

            IRCode* toFree = ir;
            ir = ir->next;
            list->size--;
            free(toFree);
        } else {
            prev = ir;
            ir = ir->next;
        }
    }
}

/* 综合优化 */
void optimizeIR(IRContext* ctx) {
    if (!ctx || !ctx->code) return;

    printf("\n=== Code Optimization ===\n");
    int originalSize = ctx->code->size;

    // 常量折叠
    constantFolding(ctx->code);
    printf("After constant folding: %d instructions\n", ctx->code->size);

    // 死代码消除
    deadCodeElimination(ctx->code);
    printf("After dead code elimination: %d instructions\n", ctx->code->size);

    int saved = originalSize - ctx->code->size;
    if (saved > 0) {
        printf("Optimization saved %d instructions (%.1f%%)\n",
               saved, (saved * 100.0) / originalSize);
    } else {
        printf("No optimizations applied.\n");
    }
}
