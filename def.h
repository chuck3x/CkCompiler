#ifndef DEF_H
#define DEF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * AST 节点类型枚举
 */
typedef enum {
    NODE_PROGRAM,           // 根节点
    NODE_STATEMENT_LIST,    // 语句列表
    NODE_BLOCK,             // 复合语句 { ... }

    /* 声明 */
    NODE_DECLARATION_LIST,  // 声明列表 (int a, b[10];)
    NODE_VAR_DECL,          // 变量声明 (e.g., a)
    NODE_ARRAY_DECL,        // 数组声明 (e.g., b[10])
    NODE_STRUCT_DECL,       // 结构体声明
    NODE_STRUCT_DEF,        // 结构体定义
    NODE_MEMBER_DECL,       // 结构体成员声明
    NODE_TYPE,              // 类型 (e.g., "int", "float")
    
    NODE_FUNC_DECL,         /* <-- 新增: 函数定义 */

    /* 语句 */
    NODE_IF_STMT,           // If 语句
    NODE_WHILE_STMT,        // While 语句
    NODE_FOR_STMT,          // For 语句
    NODE_SWITCH_STMT,       // Switch 语句
    NODE_CASE_STMT,         // Case 语句
    NODE_DEFAULT_STMT,      // Default 语句
    NODE_ASSIGN_STMT,       // 赋值 =
    NODE_EXPRESSION_STMT,   // 表达式语句 (e.g., a++;)
    NODE_BREAK,
    NODE_CONTINUE,

    /* 运算符 (赋值) */
    NODE_ADD_ASSIGN,        // +=
    NODE_SUB_ASSIGN,        // -=
    NODE_MUL_ASSIGN,        // *=
    NODE_DIV_ASSIGN,        // /=

    /* 运算符 (二元) */
    NODE_ADD,               // +
    NODE_SUB,               // -
    NODE_MUL,               // *
    NODE_DIV,               // /
    NODE_EQ,                // ==
    NODE_NEQ,               // !=
    NODE_LT,                // <
    NODE_GT,                // >
    NODE_LE,                // <=
    NODE_GE,                // >=

    /* 运算符 (一元) */
    NODE_PRE_INC,           // ++a
    NODE_PRE_DEC,           // --a
    NODE_POST_INC,          // a++
    NODE_POST_DEC,          // a--
    NODE_UMINUS,            // -a (一元负号)
    NODE_NOT,               // !a (逻辑非)

    /* 数组 */
    NODE_ARRAY_ACCESS,      // 数组访问 a[i]

    /* 结构体 */
    NODE_MEMBER_ACCESS,     // 成员访问 struct.member

    /* 字面量和标识符 */
    NODE_ID,                // 标识符
    NODE_INT_LITERAL,       // 整数字面量
    NODE_FLOAT_LITERAL,     // 浮点字面量
    NODE_CHAR_LITERAL,      // 字符字面量
    NODE_STRING_LITERAL     // 字符串字面量

} NodeType;

/*
 * AST 节点结构 (保持不变)
 */
typedef struct AstNode {
    int line;                     
    NodeType type;                
    char* value;                  
    struct AstNode *child;        
    struct AstNode *sibling;      
} AstNode;

/*
 * 辅助函数声明 (保持不变)
 */
AstNode* newNode(NodeType type, int line, char* value);
void linkNodes(AstNode* parent, AstNode* child);
void displayAST(AstNode* node, int indent);

#endif