#include "semantic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========== 符号表管理函数实现 ========== */

SymbolTable* createSymbolTable() {
    SymbolTable* table = (SymbolTable*)malloc(sizeof(SymbolTable));
    table->head = NULL;
    table->size = 0;
    return table;
}

void destroySymbolTable(SymbolTable* table) {
    if (!table) return;

    SymbolEntry* current = table->head;
    while (current) {
        SymbolEntry* next = current->next;
        if (current->name) free(current->name);
        if (current->arrayInfo) {
            if (current->arrayInfo->dimensions) free(current->arrayInfo->dimensions);
            if (current->arrayInfo->data) free(current->arrayInfo->data);
            free(current->arrayInfo);
        }
        free(current);
        current = next;
    }
    free(table);
}

SymbolEntry* lookupSymbol(SymbolTable* table, const char* name) {
    if (!table || !name) return NULL;

    SymbolEntry* current = table->head;
    while (current) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

SymbolEntry* insertSymbol(SymbolTable* table, const char* name, DataType type, int line) {
    if (!table || !name) return NULL;

    SymbolEntry* entry = (SymbolEntry*)malloc(sizeof(SymbolEntry));
    entry->name = strdup(name);
    entry->type = type;
    entry->value.intVal = 0;
    entry->arrayInfo = NULL;
    entry->structInfo = NULL;
    entry->line = line;
    entry->initialized = false;
    entry->next = table->head;

    table->head = entry;
    table->size++;

    return entry;
}

void updateSymbol(SymbolEntry* entry, SymbolValue value, DataType type) {
    if (!entry) return;
    entry->value = value;
    entry->type = type;
    entry->initialized = true;
}

void displaySymbolTable(SymbolTable* table) {
    if (!table) return;

    printf("\n========== Symbol Table ==========\n");
    printf("%-15s %-10s %-15s %-10s %-10s\n", "Name", "Type", "Value", "Init", "Line");
    printf("----------------------------------------------------------\n");

    SymbolEntry* current = table->head;
    while (current) {
        printf("%-15s %-10s ", current->name, dataTypeToString(current->type));

        if (current->initialized) {
            if (current->type == TYPE_INT) {
                printf("%-15d ", current->value.intVal);
            } else if (current->type == TYPE_FLOAT) {
                printf("%-15f ", current->value.floatVal);
            } else if (current->type == TYPE_CHAR) {
                printf("%-15c ", current->value.charVal);
            } else if (current->type == TYPE_ARRAY) {
                printf("%-15s ", "[array]");
            } else {
                printf("%-15s ", "-");
            }
            printf("%-10s ", "Yes");
        } else {
            printf("%-15s %-10s ", "-", "No");
        }

        printf("%-10d\n", current->line);
        current = current->next;
    }
    printf("==================================\n\n");
}

/* ========== 语义分析上下文 ========== */

SemanticContext* createSemanticContext(bool showSymbolTable) {
    SemanticContext* ctx = (SemanticContext*)malloc(sizeof(SemanticContext));
    ctx->symTable = createSymbolTable();
    ctx->inLoop = 0;
    ctx->errorCount = 0;
    ctx->showSymbolTable = showSymbolTable;
    return ctx;
}

void destroySemanticContext(SemanticContext* ctx) {
    if (!ctx) return;
    destroySymbolTable(ctx->symTable);
    free(ctx);
}

void reportSemanticError(SemanticContext* ctx, SemanticErrorType errType, int line, const char* msg) {
    ctx->errorCount++;
    fprintf(stderr, "[Semantic Error] Line %d: %s - %s\n",
            line, semanticErrorToString(errType), msg);
}

/* ========== 辅助函数 ========== */

const char* dataTypeToString(DataType type) {
    switch (type) {
        case TYPE_INT: return "int";
        case TYPE_FLOAT: return "float";
        case TYPE_CHAR: return "char";
        case TYPE_ARRAY: return "array";
        case TYPE_STRUCT: return "struct";
        case TYPE_VOID: return "void";
        case TYPE_UNKNOWN: return "unknown";
        default: return "???";
    }
}

const char* semanticErrorToString(SemanticErrorType errType) {
    switch (errType) {
        case ERR_UNDEFINED_VAR: return "Undefined variable";
        case ERR_REDEFINED_VAR: return "Variable redefinition";
        case ERR_TYPE_MISMATCH: return "Type mismatch";
        case ERR_ARRAY_REQUIRED: return "Array type required";
        case ERR_NOT_ARRAY: return "Not an array";
        case ERR_ARRAY_DIM_MISMATCH: return "Array dimension mismatch";
        case ERR_INVALID_ARRAY_INDEX: return "Invalid array index";
        case ERR_BREAK_OUTSIDE_LOOP: return "Break outside loop";
        case ERR_CONTINUE_OUTSIDE_LOOP: return "Continue outside loop";
        case ERR_INVALID_LVALUE: return "Invalid lvalue";
        case ERR_DIVISION_BY_ZERO: return "Division by zero";
        case ERR_UNINITIALIZED_VAR: return "Uninitialized variable";
        case ERR_INVALID_OPERATOR: return "Invalid operator";
        case ERR_ARRAY_SIZE_INVALID: return "Invalid array size";
        case ERR_TOO_MANY_DIMENSIONS: return "Too many dimensions";
        case ERR_CONST_ASSIGN: return "Assignment to constant";
        case ERR_INVALID_INCREMENT: return "Invalid increment/decrement";
        case ERR_CHAR_ARITHMETIC: return "Invalid char arithmetic";
        default: return "Unknown error";
    }
}

DataType stringToDataType(const char* str) {
    if (strcmp(str, "int") == 0) return TYPE_INT;
    if (strcmp(str, "float") == 0) return TYPE_FLOAT;
    if (strcmp(str, "char") == 0) return TYPE_CHAR;
    return TYPE_UNKNOWN;
}

bool isNumericType(DataType type) {
    return type == TYPE_INT || type == TYPE_FLOAT;
}

DataType promoteTypes(DataType t1, DataType t2) {
    if (t1 == TYPE_FLOAT || t2 == TYPE_FLOAT) return TYPE_FLOAT;
    if (t1 == TYPE_INT && t2 == TYPE_INT) return TYPE_INT;
    return TYPE_UNKNOWN;
}

/* ========== 前向声明 ========== */
static void analyzeDeclarationList(AstNode* node, SemanticContext* ctx);
static void analyzeStatement(AstNode* node, SemanticContext* ctx);

/* ========== 表达式求值 ========== */

EvalResult evaluateExpression(AstNode* node, SemanticContext* ctx) {
    EvalResult result = {TYPE_UNKNOWN, {0}, false};

    if (!node) return result;

    switch (node->type) {
        case NODE_INT_LITERAL: {
            result.type = TYPE_INT;
            result.value.intVal = atoi(node->value);
            result.isValid = true;
            break;
        }

        case NODE_FLOAT_LITERAL: {
            result.type = TYPE_FLOAT;
            result.value.floatVal = atof(node->value);
            result.isValid = true;
            break;
        }

        case NODE_CHAR_LITERAL: {
            result.type = TYPE_CHAR;
            // 处理字符字面量（包括转义字符）
            if (node->value[1] == '\\') {
                switch (node->value[2]) {
                    case 'n': result.value.charVal = '\n'; break;
                    case 't': result.value.charVal = '\t'; break;
                    case '\\': result.value.charVal = '\\'; break;
                    case '\'': result.value.charVal = '\''; break;
                    default: result.value.charVal = node->value[2]; break;
                }
            } else {
                result.value.charVal = node->value[1];
            }
            result.isValid = true;
            break;
        }

        case NODE_ID: {
            SymbolEntry* entry = lookupSymbol(ctx->symTable, node->value);
            if (!entry) {
                reportSemanticError(ctx, ERR_UNDEFINED_VAR, node->line, node->value);
                return result;
            }
            if (!entry->initialized) {
                reportSemanticError(ctx, ERR_UNINITIALIZED_VAR, node->line, node->value);
                return result;
            }
            result.type = entry->type;
            result.value = entry->value;
            result.isValid = true;
            break;
        }

        case NODE_ARRAY_ACCESS: {
            // 数组访问: arr[index] 或 arr[i][j]
            AstNode* arrNode = node->child;
            AstNode* indexNode = arrNode->sibling;

            // 获取基础数组名（可能是嵌套的数组访问）
            char* arrayName = NULL;
            if (arrNode->type == NODE_ID) {
                arrayName = arrNode->value;
            } else if (arrNode->type == NODE_ARRAY_ACCESS) {
                // 嵌套数组访问，递归求值
                EvalResult arrVal = evaluateExpression(arrNode, ctx);
                if (!arrVal.isValid) return result;
                // 简化处理：返回数组元素类型的默认值
                result.type = arrVal.type;
                result.value.intVal = 0;
                result.isValid = true;
                return result;
            } else {
                reportSemanticError(ctx, ERR_INVALID_LVALUE, node->line, "Array access requires identifier or array expression");
                return result;
            }

            SymbolEntry* entry = lookupSymbol(ctx->symTable, arrayName);
            if (!entry) {
                reportSemanticError(ctx, ERR_UNDEFINED_VAR, node->line, arrayName);
                return result;
            }

            if (entry->type != TYPE_ARRAY) {
                reportSemanticError(ctx, ERR_NOT_ARRAY, node->line, arrayName);
                return result;
            }

            // 求值索引表达式
            if (indexNode) {
                EvalResult indexVal = evaluateExpression(indexNode, ctx);
                if (!indexVal.isValid) return result;
            }

            // 简化处理：假设数组元素为0（完整实现需要计算索引并访问数据）
            result.type = entry->arrayInfo->elementType;
            result.value.intVal = 0;
            result.isValid = true;
            break;
        }

        case NODE_ADD:
        case NODE_SUB:
        case NODE_MUL:
        case NODE_DIV: {
            EvalResult left = evaluateExpression(node->child, ctx);
            EvalResult right = evaluateExpression(node->child->sibling, ctx);

            if (!left.isValid || !right.isValid) return result;

            if (!isNumericType(left.type) || !isNumericType(right.type)) {
                reportSemanticError(ctx, ERR_TYPE_MISMATCH, node->line, "Arithmetic requires numeric types");
                return result;
            }

            result.type = promoteTypes(left.type, right.type);
            result.isValid = true;

            // 执行计算
            float leftVal = (left.type == TYPE_FLOAT) ? left.value.floatVal : (float)left.value.intVal;
            float rightVal = (right.type == TYPE_FLOAT) ? right.value.floatVal : (float)right.value.intVal;

            float resultVal = 0;
            switch (node->type) {
                case NODE_ADD: resultVal = leftVal + rightVal; break;
                case NODE_SUB: resultVal = leftVal - rightVal; break;
                case NODE_MUL: resultVal = leftVal * rightVal; break;
                case NODE_DIV:
                    if (rightVal == 0) {
                        reportSemanticError(ctx, ERR_DIVISION_BY_ZERO, node->line, "Division by zero");
                        return result;
                    }
                    resultVal = leftVal / rightVal;
                    break;
                default: break;
            }

            if (result.type == TYPE_FLOAT) {
                result.value.floatVal = resultVal;
            } else {
                result.value.intVal = (int)resultVal;
            }
            break;
        }

        case NODE_LT:
        case NODE_GT:
        case NODE_LE:
        case NODE_GE:
        case NODE_EQ:
        case NODE_NEQ: {
            EvalResult left = evaluateExpression(node->child, ctx);
            EvalResult right = evaluateExpression(node->child->sibling, ctx);

            if (!left.isValid || !right.isValid) return result;

            result.type = TYPE_INT;
            result.isValid = true;

            float leftVal = (left.type == TYPE_FLOAT) ? left.value.floatVal : (float)left.value.intVal;
            float rightVal = (right.type == TYPE_FLOAT) ? right.value.floatVal : (float)right.value.intVal;

            switch (node->type) {
                case NODE_LT: result.value.intVal = (leftVal < rightVal); break;
                case NODE_GT: result.value.intVal = (leftVal > rightVal); break;
                case NODE_LE: result.value.intVal = (leftVal <= rightVal); break;
                case NODE_GE: result.value.intVal = (leftVal >= rightVal); break;
                case NODE_EQ: result.value.intVal = (leftVal == rightVal); break;
                case NODE_NEQ: result.value.intVal = (leftVal != rightVal); break;
                default: break;
            }
            break;
        }

        case NODE_UMINUS: {
            EvalResult operand = evaluateExpression(node->child, ctx);
            if (!operand.isValid) return result;

            if (!isNumericType(operand.type)) {
                reportSemanticError(ctx, ERR_TYPE_MISMATCH, node->line, "Unary minus requires numeric type");
                return result;
            }

            result.type = operand.type;
            result.isValid = true;

            if (operand.type == TYPE_FLOAT) {
                result.value.floatVal = -operand.value.floatVal;
            } else {
                result.value.intVal = -operand.value.intVal;
            }
            break;
        }

        case NODE_NOT: {
            EvalResult operand = evaluateExpression(node->child, ctx);
            if (!operand.isValid) return result;

            result.type = TYPE_INT;
            result.isValid = true;

            int val = 0;
            if (operand.type == TYPE_INT) val = operand.value.intVal;
            else if (operand.type == TYPE_FLOAT) val = (operand.value.floatVal != 0.0);
            else if (operand.type == TYPE_CHAR) val = operand.value.charVal;

            result.value.intVal = !val;
            break;
        }

        case NODE_PRE_INC:
        case NODE_PRE_DEC:
        case NODE_POST_INC:
        case NODE_POST_DEC: {
            AstNode* operand = node->child;
            if (operand->type != NODE_ID && operand->type != NODE_ARRAY_ACCESS) {
                reportSemanticError(ctx, ERR_INVALID_LVALUE, node->line, "Increment/decrement requires lvalue");
                return result;
            }

            EvalResult operandVal = evaluateExpression(operand, ctx);
            if (!operandVal.isValid) return result;

            if (!isNumericType(operandVal.type)) {
                reportSemanticError(ctx, ERR_INVALID_INCREMENT, node->line, "Increment/decrement requires numeric type");
                return result;
            }

            result = operandVal;
            result.isValid = true;

            // 更新符号表中的值
            if (operand->type == NODE_ID) {
                SymbolEntry* entry = lookupSymbol(ctx->symTable, operand->value);
                if (entry) {
                    SymbolValue newVal = operandVal.value;
                    if (operandVal.type == TYPE_INT) {
                        newVal.intVal += (node->type == NODE_PRE_INC || node->type == NODE_POST_INC) ? 1 : -1;
                    } else {
                        newVal.floatVal += (node->type == NODE_PRE_INC || node->type == NODE_POST_INC) ? 1.0 : -1.0;
                    }
                    updateSymbol(entry, newVal, operandVal.type);

                    // 前置返回新值，后置返回旧值
                    if (node->type == NODE_PRE_INC || node->type == NODE_PRE_DEC) {
                        result.value = newVal;
                    }
                }
            }
            break;
        }

        default:
            break;
    }

    return result;
}

/* ========== 语句执行 ========== */

void executeStatement(AstNode* node, SemanticContext* ctx) {
    if (!node) return;

    switch (node->type) {
        case NODE_ASSIGN_STMT:
        case NODE_ADD_ASSIGN:
        case NODE_SUB_ASSIGN:
        case NODE_MUL_ASSIGN:
        case NODE_DIV_ASSIGN: {
            AstNode* lvalue = node->child;
            AstNode* rvalue = lvalue->sibling;

            // 检查左值
            if (lvalue->type != NODE_ID && lvalue->type != NODE_ARRAY_ACCESS) {
                reportSemanticError(ctx, ERR_INVALID_LVALUE, node->line, "Assignment requires lvalue");
                return;
            }

            // 计算右值
            EvalResult rval = evaluateExpression(rvalue, ctx);
            if (!rval.isValid) return;

            // 处理标识符赋值
            if (lvalue->type == NODE_ID) {
                SymbolEntry* entry = lookupSymbol(ctx->symTable, lvalue->value);

                if (node->type != NODE_ASSIGN_STMT) {
                    // 复合赋值操作符需要变量已存在
                    if (!entry) {
                        reportSemanticError(ctx, ERR_UNDEFINED_VAR, node->line, lvalue->value);
                        return;
                    }
                    if (!entry->initialized) {
                        reportSemanticError(ctx, ERR_UNINITIALIZED_VAR, node->line, lvalue->value);
                        return;
                    }

                    // 执行复合赋值
                    EvalResult lval = evaluateExpression(lvalue, ctx);
                    if (!lval.isValid) return;

                    float leftVal = (lval.type == TYPE_FLOAT) ? lval.value.floatVal : (float)lval.value.intVal;
                    float rightVal = (rval.type == TYPE_FLOAT) ? rval.value.floatVal : (float)rval.value.intVal;
                    float resultVal = 0;

                    switch (node->type) {
                        case NODE_ADD_ASSIGN: resultVal = leftVal + rightVal; break;
                        case NODE_SUB_ASSIGN: resultVal = leftVal - rightVal; break;
                        case NODE_MUL_ASSIGN: resultVal = leftVal * rightVal; break;
                        case NODE_DIV_ASSIGN:
                            if (rightVal == 0) {
                                reportSemanticError(ctx, ERR_DIVISION_BY_ZERO, node->line, "Division by zero");
                                return;
                            }
                            resultVal = leftVal / rightVal;
                            break;
                        default: break;
                    }

                    rval.type = promoteTypes(lval.type, rval.type);
                    if (rval.type == TYPE_FLOAT) {
                        rval.value.floatVal = resultVal;
                    } else {
                        rval.value.intVal = (int)resultVal;
                    }
                }

                // 更新或插入符号表
                if (entry) {
                    updateSymbol(entry, rval.value, rval.type);
                } else {
                    entry = insertSymbol(ctx->symTable, lvalue->value, rval.type, node->line);
                    entry->value = rval.value;
                    entry->initialized = true;
                }
            }
            break;
        }

        case NODE_IF_STMT: {
            AstNode* condition = node->child;
            AstNode* thenStmt = condition->sibling;
            AstNode* elseStmt = thenStmt ? thenStmt->sibling : NULL;

            EvalResult cond = evaluateExpression(condition, ctx);
            if (!cond.isValid) return;

            int condVal = 0;
            if (cond.type == TYPE_INT) condVal = cond.value.intVal;
            else if (cond.type == TYPE_FLOAT) condVal = (cond.value.floatVal != 0.0);
            else if (cond.type == TYPE_CHAR) condVal = cond.value.charVal;

            if (condVal) {
                analyzeStatement(thenStmt, ctx);
            } else if (elseStmt) {
                analyzeStatement(elseStmt, ctx);
            }
            break;
        }

        case NODE_WHILE_STMT: {
            AstNode* condition = node->child;
            AstNode* body = condition->sibling;

            ctx->inLoop++;

            // 简化：只检查一次（完整实现需要循环执行）
            EvalResult cond = evaluateExpression(condition, ctx);
            if (cond.isValid) {
                analyzeStatement(body, ctx);
            }

            ctx->inLoop--;
            break;
        }

        case NODE_FOR_STMT: {
            AstNode* init = node->child;
            AstNode* condition = init ? init->sibling : NULL;
            AstNode* update = condition ? condition->sibling : NULL;
            AstNode* body = update ? update->sibling : NULL;

            // 先执行初始化
            if (init) executeStatement(init, ctx);

            ctx->inLoop++;

            // 检查条件和执行循环体
            if (condition) evaluateExpression(condition, ctx);
            if (body) analyzeStatement(body, ctx);
            if (update) evaluateExpression(update, ctx);

            ctx->inLoop--;
            break;
        }

        case NODE_BREAK: {
            if (ctx->inLoop == 0) {
                reportSemanticError(ctx, ERR_BREAK_OUTSIDE_LOOP, node->line, "Break must be inside a loop");
            }
            break;
        }

        case NODE_CONTINUE: {
            if (ctx->inLoop == 0) {
                reportSemanticError(ctx, ERR_CONTINUE_OUTSIDE_LOOP, node->line, "Continue must be inside a loop");
            }
            break;
        }

        case NODE_SWITCH_STMT: {
            AstNode* switchExpr = node->child;
            AstNode* caseList = switchExpr->sibling;

            // 计算switch表达式的值
            EvalResult switchVal = evaluateExpression(switchExpr, ctx);
            if (!switchVal.isValid) return;

            // switch只支持整型
            if (switchVal.type != TYPE_INT && switchVal.type != TYPE_CHAR) {
                reportSemanticError(ctx, ERR_TYPE_MISMATCH, node->line,
                    "Switch expression must be integer or char type");
                return;
            }

            ctx->inLoop++;  // switch中可以使用break

            // 分析所有case语句
            AstNode* caseStmt = caseList->child;
            bool matched = false;
            bool hasDefault = false;
            AstNode* defaultStmt = NULL;

            while (caseStmt) {
                if (caseStmt->type == NODE_CASE_STMT) {
                    AstNode* caseValue = caseStmt->child;
                    AstNode* caseBody = caseValue->sibling;

                    EvalResult caseVal = evaluateExpression(caseValue, ctx);
                    if (caseVal.isValid) {
                        // 检查case值是否为常量
                        if (caseValue->type != NODE_INT_LITERAL && caseValue->type != NODE_CHAR_LITERAL) {
                            reportSemanticError(ctx, ERR_TYPE_MISMATCH, caseStmt->line,
                                "Case value must be a constant");
                        }

                        // 简化实现：分析case语句体（完整实现需要比较值）
                        analyzeStatement(caseBody, ctx);
                    }
                } else if (caseStmt->type == NODE_DEFAULT_STMT) {
                    if (hasDefault) {
                        reportSemanticError(ctx, ERR_TYPE_MISMATCH, caseStmt->line,
                            "Multiple default labels in switch statement");
                    }
                    hasDefault = true;
                    defaultStmt = caseStmt;
                    AstNode* defaultBody = caseStmt->child;
                    analyzeStatement(defaultBody, ctx);
                }
                caseStmt = caseStmt->sibling;
            }

            ctx->inLoop--;
            break;
        }

        case NODE_CASE_STMT:
        case NODE_DEFAULT_STMT:
            // case和default语句应该在switch内部处理
            reportSemanticError(ctx, ERR_TYPE_MISMATCH, node->line,
                "Case/default must be inside a switch statement");
            break;


        case NODE_BLOCK: {
            AstNode* stmtList = node->child;
            if (stmtList) {
                analyzeStatement(stmtList, ctx);
            }
            break;
        }

        case NODE_STATEMENT_LIST: {
            AstNode* stmt = node->child;
            while (stmt) {
                analyzeStatement(stmt, ctx);
                stmt = stmt->sibling;
            }
            break;
        }

        default:
            // 表达式语句
            evaluateExpression(node, ctx);
            break;
    }
}

/* ========== 声明分析 ========== */

static void analyzeDeclarationList(AstNode* node, SemanticContext* ctx) {
    if (!node || node->type != NODE_DECLARATION_LIST) return;

    AstNode* decl = node->child;
    while (decl) {
        if (decl->type == NODE_VAR_DECL) {
            AstNode* typeNode = decl->child;
            AstNode* idNode = typeNode->sibling;

            if (typeNode && idNode) {
                DataType type = stringToDataType(typeNode->value);
                const char* varName = idNode->value;

                // 检查重定义
                SymbolEntry* existing = lookupSymbol(ctx->symTable, varName);
                if (existing) {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Variable '%s' already defined at line %d", varName, existing->line);
                    reportSemanticError(ctx, ERR_REDEFINED_VAR, idNode->line, msg);
                } else {
                    insertSymbol(ctx->symTable, varName, type, idNode->line);
                }
            }
        } else if (decl->type == NODE_ARRAY_DECL) {
            AstNode* typeNode = decl->child;
            AstNode* idNode = typeNode->sibling;
            AstNode* dimNode = idNode->sibling;

            if (typeNode && idNode) {
                DataType elemType = stringToDataType(typeNode->value);
                const char* arrayName = idNode->value;

                // 检查重定义
                SymbolEntry* existing = lookupSymbol(ctx->symTable, arrayName);
                if (existing) {
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Array '%s' already defined at line %d", arrayName, existing->line);
                    reportSemanticError(ctx, ERR_REDEFINED_VAR, idNode->line, msg);
                } else {
                    SymbolEntry* entry = insertSymbol(ctx->symTable, arrayName, TYPE_ARRAY, idNode->line);

                    // 创建数组信息
                    ArrayInfo* arrInfo = (ArrayInfo*)malloc(sizeof(ArrayInfo));
                    arrInfo->elementType = elemType;
                    arrInfo->dimCount = 0;
                    arrInfo->dimensions = NULL;
                    arrInfo->data = NULL;

                    // 计算维度数量
                    AstNode* dim = dimNode;
                    while (dim) {
                        arrInfo->dimCount++;
                        dim = dim->sibling;
                    }

                    if (arrInfo->dimCount > 10) {
                        reportSemanticError(ctx, ERR_TOO_MANY_DIMENSIONS, idNode->line, arrayName);
                    }

                    entry->arrayInfo = arrInfo;
                    entry->initialized = true;
                }
            }
        }

        decl = decl->sibling;
    }
}

static void analyzeStatement(AstNode* node, SemanticContext* ctx) {
    if (!node) return;

    if (node->type == NODE_DECLARATION_LIST) {
        analyzeDeclarationList(node, ctx);
    } else {
        executeStatement(node, ctx);
    }
}

/* ========== 程序分析入口 ========== */

void analyzeProgram(AstNode* root, SemanticContext* ctx) {
    if (!root || !ctx) return;

    printf("\n========== Starting Semantic Analysis ==========\n");

    // 遍历程序节点
    AstNode* node = (root->type == NODE_PROGRAM) ? root->child : root;

    while (node) {
        if (node->type == NODE_FUNC_DECL) {
            // 函数定义：提取函数体并分析
            AstNode* returnType = node->child;
            AstNode* funcName = returnType->sibling;
            AstNode* funcBody = funcName->sibling;

            printf("Analyzing function: %s\n", funcName->value);

            if (funcBody) {
                analyzeStatement(funcBody, ctx);
            }
        } else {
            // 全局声明或语句
            analyzeStatement(node, ctx);
        }

        node = node->sibling;
    }

    printf("\n========== Semantic Analysis Complete ==========\n");
    printf("Total errors: %d\n", ctx->errorCount);

    if (ctx->showSymbolTable) {
        displaySymbolTable(ctx->symTable);
    }
}
