#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "def.h"
#include <stdbool.h>

/* 符号表中的数据类型 */
typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_CHAR,
    TYPE_ARRAY,
    TYPE_STRUCT,
    TYPE_VOID,
    TYPE_UNKNOWN
} DataType;

/* 符号值联合体 */
typedef union {
    int intVal;
    float floatVal;
    char charVal;
} SymbolValue;

/* 数组信息 */
typedef struct {
    DataType elementType;  // 数组元素类型
    int* dimensions;       // 各维度大小
    int dimCount;          // 维度数量
    void* data;            // 数组数据（解释执行时使用）
} ArrayInfo;

/* 结构体成员 */
typedef struct StructMember {
    char* name;                    // 成员名
    DataType type;                 // 成员类型
    int offset;                    // 成员偏移量
    struct StructMember* next;     // 下一个成员
} StructMember;

/* 结构体信息 */
typedef struct {
    char* name;            // 结构体名称
    StructMember* members; // 成员列表
    int size;              // 结构体大小
} StructInfo;

/* 符号表项 */
typedef struct SymbolEntry {
    char* name;                    // 变量名
    DataType type;                 // 数据类型
    SymbolValue value;             // 变量值
    ArrayInfo* arrayInfo;          // 数组信息（如果是数组）
    StructInfo* structInfo;        // 结构体信息（如果是结构体）
    int line;                      // 定义行号
    bool initialized;              // 是否已初始化
    struct SymbolEntry* next;      // 链表下一项
} SymbolEntry;

/* 符号表 */
typedef struct {
    SymbolEntry* head;             // 符号表头
    int size;                      // 符号表大小
} SymbolTable;

/* 语义错误类型 */
typedef enum {
    ERR_UNDEFINED_VAR,              // 1. 使用未定义的变量
    ERR_REDEFINED_VAR,              // 2. 变量重复定义
    ERR_TYPE_MISMATCH,              // 3. 类型不匹配
    ERR_ARRAY_REQUIRED,             // 4. 需要数组类型
    ERR_NOT_ARRAY,                  // 5. 变量不是数组
    ERR_ARRAY_DIM_MISMATCH,         // 6. 数组维度不匹配
    ERR_INVALID_ARRAY_INDEX,        // 7. 无效的数组索引
    ERR_BREAK_OUTSIDE_LOOP,         // 8. break语句不在循环中
    ERR_CONTINUE_OUTSIDE_LOOP,      // 9. continue语句不在循环中
    ERR_INVALID_LVALUE,             // 10. 无效的左值
    ERR_DIVISION_BY_ZERO,           // 11. 除零错误
    ERR_UNINITIALIZED_VAR,          // 12. 使用未初始化的变量
    ERR_INVALID_OPERATOR,           // 13. 无效的操作符
    ERR_ARRAY_SIZE_INVALID,         // 14. 数组大小无效（必须为正整数）
    ERR_TOO_MANY_DIMENSIONS,        // 15. 数组维度过多
    ERR_CONST_ASSIGN,               // 16. 给常量赋值
    ERR_INVALID_INCREMENT,          // 17. 无效的自增/自减操作
    ERR_CHAR_ARITHMETIC,            // 18. 字符类型不支持某些算术运算
} SemanticErrorType;

/* 语义分析上下文 */
typedef struct {
    SymbolTable* symTable;         // 符号表
    int inLoop;                    // 是否在循环中（用于检查break/continue）
    int errorCount;                // 错误计数
    bool showSymbolTable;          // 是否显示符号表
} SemanticContext;

/* 表达式求值结果 */
typedef struct {
    DataType type;
    SymbolValue value;
    bool isValid;                  // 是否有效（无语义错误）
} EvalResult;

/* ========== 符号表管理函数 ========== */
SymbolTable* createSymbolTable();
void destroySymbolTable(SymbolTable* table);
SymbolEntry* lookupSymbol(SymbolTable* table, const char* name);
SymbolEntry* insertSymbol(SymbolTable* table, const char* name, DataType type, int line);
void updateSymbol(SymbolEntry* entry, SymbolValue value, DataType type);
void displaySymbolTable(SymbolTable* table);

/* ========== 语义分析函数 ========== */
SemanticContext* createSemanticContext(bool showSymbolTable);
void destroySemanticContext(SemanticContext* ctx);
void reportSemanticError(SemanticContext* ctx, SemanticErrorType errType, int line, const char* msg);
void analyzeProgram(AstNode* root, SemanticContext* ctx);

/* ========== 解释执行函数 ========== */
EvalResult evaluateExpression(AstNode* node, SemanticContext* ctx);
void executeStatement(AstNode* node, SemanticContext* ctx);

/* ========== 辅助函数 ========== */
const char* dataTypeToString(DataType type);
const char* semanticErrorToString(SemanticErrorType errType);
DataType stringToDataType(const char* str);
bool isNumericType(DataType type);
DataType promoteTypes(DataType t1, DataType t2);

#endif
