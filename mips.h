#ifndef MIPS_H
#define MIPS_H

#include "ircode.h"
#include <stdbool.h>

/* MIPS寄存器 */
typedef enum {
    REG_ZERO = 0,   // $zero (常量0)
    REG_AT,         // $at (汇编器临时)
    REG_V0, REG_V1, // $v0-$v1 (返回值)
    REG_A0, REG_A1, REG_A2, REG_A3, // $a0-$a3 (参数)
    REG_T0, REG_T1, REG_T2, REG_T3, // $t0-$t9 (临时寄存器)
    REG_T4, REG_T5, REG_T6, REG_T7,
    REG_T8, REG_T9,
    REG_S0, REG_S1, REG_S2, REG_S3, // $s0-$s7 (保存寄存器)
    REG_S4, REG_S5, REG_S6, REG_S7,
    REG_K0, REG_K1, // $k0-$k1 (内核)
    REG_GP,         // $gp (全局指针)
    REG_SP,         // $sp (栈指针)
    REG_FP,         // $fp (帧指针)
    REG_RA,         // $ra (返回地址)
    REG_COUNT
} MIPSRegister;

/* 变量位置信息 */
typedef enum {
    LOC_REG,        // 在寄存器中
    LOC_STACK,      // 在栈上
    LOC_GLOBAL      // 全局变量（在数据段）
} VarLocation;

typedef struct {
    VarLocation location;
    union {
        MIPSRegister reg;       // 寄存器编号
        int stackOffset;        // 栈偏移量
        char* globalLabel;      // 全局变量标签
    } u;
} VarInfo;

/* 寄存器分配器 */
typedef struct {
    bool regUsed[REG_COUNT];        // 寄存器使用状态
    Operand regContent[REG_COUNT];  // 寄存器内容
    int stackSize;                  // 栈大小
} RegisterAllocator;

/* MIPS代码生成上下文 */
typedef struct {
    FILE* output;                   // 输出文件
    RegisterAllocator* allocator;   // 寄存器分配器
    bool showMIPS;                  // 是否显示MIPS代码
} MIPSContext;

/* ========== 寄存器管理 ========== */
RegisterAllocator* createRegisterAllocator();
void destroyRegisterAllocator(RegisterAllocator* allocator);
MIPSRegister allocateRegister(RegisterAllocator* allocator, Operand op);
void freeRegister(RegisterAllocator* allocator, MIPSRegister reg);
const char* getRegisterName(MIPSRegister reg);

/* ========== MIPS代码生成 ========== */
MIPSContext* createMIPSContext(FILE* output, bool showMIPS);
void destroyMIPSContext(MIPSContext* ctx);
void generateMIPSCode(IRContext* irCtx, MIPSContext* mipsCtx);
void generateMIPSInstruction(IRCode* ir, MIPSContext* ctx);

/* ========== MIPS指令发射 ========== */
void emitMIPSComment(MIPSContext* ctx, const char* comment);
void emitMIPSLabel(MIPSContext* ctx, const char* label);
void emitMIPSDirective(MIPSContext* ctx, const char* directive);
void emitMIPSInstruction(MIPSContext* ctx, const char* op, const char* args);

#endif
