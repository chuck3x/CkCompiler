#ifndef IRCODE_H
#define IRCODE_H

#include "def.h"
#include "semantic.h"
#include <stdbool.h>

/* 三地址码操作类型 */
typedef enum {
    /* 算术运算 */
    IR_ADD,         // t1 = t2 + t3
    IR_SUB,         // t1 = t2 - t3
    IR_MUL,         // t1 = t2 * t3
    IR_DIV,         // t1 = t2 / t3
    IR_NEG,         // t1 = -t2

    /* 逻辑运算 */
    IR_NOT,         // t1 = !t2

    /* 关系运算 */
    IR_LT,          // t1 = t2 < t3
    IR_GT,          // t1 = t2 > t3
    IR_LE,          // t1 = t2 <= t3
    IR_GE,          // t1 = t2 >= t3
    IR_EQ,          // t1 = t2 == t3
    IR_NE,          // t1 = t2 != t3

    /* 赋值 */
    IR_ASSIGN,      // t1 = t2
    IR_LOAD_IMM,    // t1 = constant

    /* 数组访问 */
    IR_ARRAY_READ,  // t1 = t2[t3]
    IR_ARRAY_WRITE, // t1[t2] = t3
    IR_ADDR,        // t1 = &t2 (取地址)

    /* 控制流 */
    IR_LABEL,       // label L:
    IR_GOTO,        // goto L
    IR_IF_FALSE,    // if false t1 goto L
    IR_IF_TRUE,     // if true t1 goto L

    /* 函数相关 */
    IR_FUNC_BEGIN,  // function f begin
    IR_FUNC_END,    // function f end
    IR_RETURN,      // return t1
    IR_PARAM,       // param t1
    IR_CALL,        // t1 = call f, n

    /* 其他 */
    IR_NOP          // no operation
} IROpCode;

/* 操作数类型 */
typedef enum {
    OP_TEMP,        // 临时变量 (t1, t2, ...)
    OP_VAR,         // 程序变量
    OP_CONST_INT,   // 整数常量
    OP_CONST_FLOAT, // 浮点常量
    OP_CONST_CHAR,  // 字符常量
    OP_LABEL,       // 标签
    OP_FUNC,        // 函数名
    OP_NONE         // 无操作数
} OperandType;

/* 操作数 */
typedef struct Operand {
    OperandType type;
    union {
        int tempNo;         // 临时变量编号
        char* varName;      // 变量名
        int intVal;         // 整数值
        float floatVal;     // 浮点值
        char charVal;       // 字符值
        int labelNo;        // 标签编号
        char* funcName;     // 函数名
    } u;
} Operand;

/* 三地址码指令 */
typedef struct IRCode {
    IROpCode op;            // 操作码
    Operand result;         // 结果操作数
    Operand arg1;           // 第一个参数
    Operand arg2;           // 第二个参数
    struct IRCode* next;    // 链表下一条指令
    int line;               // 源代码行号（用于调试）
} IRCode;

/* 中间代码链表 */
typedef struct IRList {
    IRCode* head;
    IRCode* tail;
    int size;
} IRList;

/* 中间代码生成上下文 */
typedef struct {
    IRList* code;           // 指令链表
    int tempCount;          // 临时变量计数
    int labelCount;         // 标签计数
    bool showIR;            // 是否显示中间代码
} IRContext;

/* ========== 操作数创建函数 ========== */
Operand newTempOperand(int tempNo);
Operand newVarOperand(const char* varName);
Operand newConstIntOperand(int val);
Operand newConstFloatOperand(float val);
Operand newConstCharOperand(char val);
Operand newLabelOperand(int labelNo);
Operand newFuncOperand(const char* funcName);
Operand newNoneOperand();

/* ========== 中间代码管理函数 ========== */
IRContext* createIRContext(bool showIR);
void destroyIRContext(IRContext* ctx);
IRList* createIRList();
void destroyIRList(IRList* list);

/* ========== 指令生成函数 ========== */
IRCode* newIRCode(IROpCode op, Operand result, Operand arg1, Operand arg2, int line);
void appendIRCode(IRList* list, IRCode* code);
void emitIRCode(IRContext* ctx, IROpCode op, Operand result, Operand arg1, Operand arg2, int line);

/* ========== 临时变量和标签生成 ========== */
int newTemp(IRContext* ctx);
int newLabel(IRContext* ctx);

/* ========== 中间代码生成（从AST） ========== */
void generateIRProgram(AstNode* root, IRContext* ctx);
Operand generateIRExpression(AstNode* node, IRContext* ctx);
void generateIRStatement(AstNode* node, IRContext* ctx);

/* ========== 中间代码显示 ========== */
void displayIRCode(IRContext* ctx);
void printOperand(Operand op);
const char* irOpCodeToString(IROpCode op);

/* ========== 基本块相关 ========== */
typedef struct BasicBlock {
    int id;                     // 基本块ID
    IRCode* start;              // 开始指令
    IRCode* end;                // 结束指令
    struct BasicBlock** succs;  // 后继基本块数组
    int succCount;              // 后继数量
    struct BasicBlock** preds;  // 前驱基本块数组
    int predCount;              // 前驱数量
    struct BasicBlock* next;    // 链表下一个基本块
} BasicBlock;

typedef struct {
    BasicBlock* head;
    int blockCount;
} CFG;

/* 基本块划分和控制流图构建 */
CFG* buildCFG(IRList* irList);
void destroyCFG(CFG* cfg);
void displayCFG(CFG* cfg);

/* ========== 优化相关 ========== */
void optimizeIR(IRContext* ctx);
void constantFolding(IRList* list);
void deadCodeElimination(IRList* list);

#endif
