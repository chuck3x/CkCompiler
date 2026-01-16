%{
    /* C 代码区 (顶部) */
    #include "def.h"
    #include "semantic.h"
    #include "ircode.h"
    #include "mips.h"

    int yyerror(const char *s);
    extern int yylex();
    extern int yylineno;
    extern FILE *yyin;

    AstNode *root = NULL;

    const char* nodeTypeToString(NodeType type);

    /* 编译选项 */
    int showAST = 1;            /* 默认显示AST */
    int doSemanticAnalysis = 0; /* 默认不做语义分析 */
    int showSymbolTable = 0;    /* 默认不显示符号表 */
    int generateIR = 0;         /* 默认不生成中间代码 */
    int showIR = 0;             /* 默认不显示中间代码 */
    int generateMIPS = 0;       /* 默认不生成MIPS代码 */
    int optimizeCode = 0;       /* 默认不优化代码 */
    char* outputFile = NULL;    /* 输出文件名 */
%}

/* 1. %union (不变) */
%union {
    char* strVal;
    struct AstNode *node;
}

/* 2. %token (不变) */
%token <strVal> ID INT_LITERAL FLOAT_LITERAL CHAR_LITERAL STRING_LITERAL
%token INT FLOAT_TYPE CHAR_TYPE IF ELSE WHILE FOR BREAK CONTINUE SWITCH CASE DEFAULT STRUCT
%token INC DEC ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN
%token EQ NEQ GE LE

/* 3. %type (修改) */
%type <node> program translation_unit statement_list statement block
%type <node> declaration declaration_list declarator array_declarator array_dimensions type_specifier
%type <node> if_statement while_statement for_statement switch_statement case_list case_statement expression_statement break_statement continue_statement
%type <node> struct_declarator struct_member_list struct_member
%type <node> expression optional_expression binary_expression unary_expression postfix_expression factor /* <-- 修复: 添加 binary_expression */
%type <node> external_declaration function_definition 

/* 4. 优先级 (不变) */
%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN
%left EQ NEQ
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!'
%right UMINUS
%right PRE_INC PRE_DEC
%left INC DEC
%left '[' ']' '(' ')'
%nonassoc IFX
%nonassoc ELSE

%%
/* * 语法规则区 (BNF) 
 */

/* 1. 顶层规则 (不变) */
program:
    translation_unit 
    { 
        root = $1; 
        $$ = $1; 
    }
    ;

translation_unit:
    external_declaration
    {
        $$ = newNode(NODE_PROGRAM, 0, NULL);
        linkNodes($$, $1);
    }
    | translation_unit external_declaration
    {
        linkNodes($1, $2); 
        $$ = $1;
    }
    ;

external_declaration:
    declaration         { $$ = $1; }
    | function_definition { $$ = $1; }
    | struct_declarator ';'
    {
        $$ = $1;  /* 结构体定义 */
    }
    ;

function_definition:
    type_specifier ID '(' ')' block
    {
        $$ = newNode(NODE_FUNC_DECL, $1->line, NULL);
        linkNodes($$, $1); 
        linkNodes($$, newNode(NODE_ID, yylineno, $2)); 
        linkNodes($$, $5); 
    }
    ;

statement_list:
    statement
    {
        $$ = newNode(NODE_STATEMENT_LIST, $1 ? $1->line : yylineno, NULL);
        linkNodes($$, $1);
    }
    | statement_list statement
    {
        linkNodes($1, $2);
        $$ = $1;
    }
    ;

statement:
    declaration         { $$ = $1; }
    | if_statement      { $$ = $1; }
    | while_statement   { $$ = $1; }
    | for_statement     { $$ = $1; }
    | switch_statement  { $$ = $1; }
    | expression_statement { $$ = $1; }
    | break_statement   { $$ = $1; }
    | continue_statement{ $$ = $1; }
    | block             { $$ = $1; }
    | ';'               { $$ = NULL; }
    ;

block:
    '{' statement_list '}'
    {
        $$ = newNode(NODE_BLOCK, yylineno, NULL);
        linkNodes($$, $2);
    }
    | '{' '}'
    {
        $$ = newNode(NODE_BLOCK, yylineno, NULL);
    }
    ;

/* 2. 声明规则 (不变) */
declaration:
    type_specifier declaration_list ';'
    {
        $$ = $2; 
        AstNode* p = $2->child;
        while (p) {
            AstNode* typeNode = newNode($1->type, $1->line, strdup($1->value)); 
            typeNode->sibling = p->child;
            p->child = typeNode;
            p = p->sibling;
        }
        free($1->value); 
        free($1);
    }
    ;

type_specifier:
    INT        { $$ = newNode(NODE_TYPE, yylineno, strdup("int")); }
    | FLOAT_TYPE { $$ = newNode(NODE_TYPE, yylineno, strdup("float")); }
    | CHAR_TYPE  { $$ = newNode(NODE_TYPE, yylineno, strdup("char")); }
    | struct_declarator { $$ = $1; }
    ;

/* 结构体声明器 */
struct_declarator:
    STRUCT ID '{' struct_member_list '}'
    {
        $$ = newNode(NODE_STRUCT_DEF, yylineno, $2);
        linkNodes($$, $4);  /* 成员列表 */
    }
    | STRUCT ID
    {
        $$ = newNode(NODE_STRUCT_DECL, yylineno, $2);
    }
    ;

struct_member_list:
    struct_member
    {
        $$ = newNode(NODE_STATEMENT_LIST, $1->line, NULL);
        linkNodes($$, $1);
    }
    | struct_member_list struct_member
    {
        linkNodes($1, $2);
        $$ = $1;
    }
    ;

struct_member:
    type_specifier ID ';'
    {
        $$ = newNode(NODE_MEMBER_DECL, yylineno, NULL);
        linkNodes($$, $1);  /* 成员类型 */
        linkNodes($$, newNode(NODE_ID, yylineno, $2));  /* 成员名 */
    }
    ;

declaration_list:
    declarator
    {
        $$ = newNode(NODE_DECLARATION_LIST, $1->line, NULL);
        linkNodes($$, $1);
    }
    | declaration_list ',' declarator
    {
        linkNodes($1, $3); 
        $$ = $1;
    }
    ;

declarator:
    ID { $$ = newNode(NODE_VAR_DECL, yylineno, NULL); linkNodes($$, newNode(NODE_ID, yylineno, $1)); }
    | array_declarator { $$ = $1; }
    ;

array_declarator:
    ID array_dimensions
    {
        $$ = newNode(NODE_ARRAY_DECL, yylineno, NULL);
        linkNodes($$, newNode(NODE_ID, yylineno, $1)); 
        linkNodes($$, $2); 
    }
    ;

array_dimensions:
    '[' expression ']'
    { $$ = $2; } 
    | array_dimensions '[' expression ']'
    { linkNodes($1, $3); $$ = $1; } 
    ;

/* 3. 语句规则 (不变) */
if_statement:
    IF '(' expression ')' statement %prec IFX
    {
        $$ = newNode(NODE_IF_STMT, yylineno, NULL);
        linkNodes($$, $3); 
        linkNodes($$, $5); 
    }
    | IF '(' expression ')' statement ELSE statement
    {
        $$ = newNode(NODE_IF_STMT, yylineno, NULL);
        linkNodes($$, $3); 
        linkNodes($$, $5); 
        linkNodes($$, $7); 
    }
    ;

while_statement:
    WHILE '(' expression ')' statement
    {
        $$ = newNode(NODE_WHILE_STMT, yylineno, NULL);
        linkNodes($$, $3); 
        linkNodes($$, $5); 
    }
    ;

for_statement:
    FOR '(' optional_expression ';' optional_expression ';' optional_expression ')' statement
    {
        $$ = newNode(NODE_FOR_STMT, yylineno, NULL);
        linkNodes($$, $3); 
        linkNodes($$, $5); 
        linkNodes($$, $7); 
        linkNodes($$, $9); 
    }
    ;

optional_expression:
    { $$ = NULL; } 
    | expression
    { $$ = $1; }
    ;

expression_statement:
    expression ';'
    { $$ = $1; }
    ;

break_statement:
    BREAK ';' { $$ = newNode(NODE_BREAK, yylineno, NULL); }
    ;

continue_statement:
    CONTINUE ';' { $$ = newNode(NODE_CONTINUE, yylineno, NULL); }
    ;

/* switch 语句 */
switch_statement:
    SWITCH '(' expression ')' '{' case_list '}'
    {
        $$ = newNode(NODE_SWITCH_STMT, yylineno, NULL);
        linkNodes($$, $3);  /* switch表达式 */
        linkNodes($$, $6);  /* case列表 */
    }
    ;

case_list:
    case_statement
    {
        $$ = newNode(NODE_STATEMENT_LIST, $1 ? $1->line : yylineno, NULL);
        linkNodes($$, $1);
    }
    | case_list case_statement
    {
        linkNodes($1, $2);
        $$ = $1;
    }
    ;

case_statement:
    CASE expression ':' statement_list
    {
        $$ = newNode(NODE_CASE_STMT, yylineno, NULL);
        linkNodes($$, $2);  /* case值 */
        linkNodes($$, $4);  /* case语句列表 */
    }
    | DEFAULT ':' statement_list
    {
        $$ = newNode(NODE_DEFAULT_STMT, yylineno, NULL);
        linkNodes($$, $3);  /* default语句列表 */
    }
    ;



/* * -----------------------------------------------------------------
 * ↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓ 关键修复区 (表达式) ↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓↓
 * -----------------------------------------------------------------
 */

/* * 4. 表达式规则 (已重构)
 * 'expression' 是顶层规则。
 * 'binary_expression' 处理所有非赋值的二元运算。
 */
expression:
    binary_expression /* 一个表达式可以是...一个二元运算 */
    { $$ = $1; }
    | unary_expression '=' expression %prec '=' /* ...或一个赋值 */
    { $$ = newNode(NODE_ASSIGN_STMT, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | unary_expression ADD_ASSIGN expression %prec ADD_ASSIGN
    { $$ = newNode(NODE_ADD_ASSIGN, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | unary_expression SUB_ASSIGN expression %prec SUB_ASSIGN
    { $$ = newNode(NODE_SUB_ASSIGN, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | unary_expression MUL_ASSIGN expression %prec MUL_ASSIGN
    { $$ = newNode(NODE_MUL_ASSIGN, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | unary_expression DIV_ASSIGN expression %prec DIV_ASSIGN
    { $$ = newNode(NODE_DIV_ASSIGN, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    ;

/* * 新增: binary_expression 规则
 * 这条规则包含了所有 "中等" 优先级的运算符。
 * (注意: 我们移除了旧的 'assignment_expression' 规则)
 */
binary_expression:
    unary_expression /* 一个二元表达式的 "基础" 是一元表达式 */
    { $$ = $1; }
    | binary_expression '+' binary_expression
    { $$ = newNode(NODE_ADD, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression '-' binary_expression
    { $$ = newNode(NODE_SUB, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression '*' binary_expression
    { $$ = newNode(NODE_MUL, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression '/' binary_expression
    { $$ = newNode(NODE_DIV, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression '<' binary_expression
    { $$ = newNode(NODE_LT, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression '>' binary_expression
    { $$ = newNode(NODE_GT, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression LE binary_expression
    { $$ = newNode(NODE_LE, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression GE binary_expression
    { $$ = newNode(NODE_GE, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression EQ binary_expression
    { $$ = newNode(NODE_EQ, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    | binary_expression NEQ binary_expression
    { $$ = newNode(NODE_NEQ, $1->line, NULL); linkNodes($$, $1); linkNodes($$, $3); }
    ;

/* unary_expression 规则 (不变) */
unary_expression:
    postfix_expression
    { $$ = $1; }
    | INC unary_expression %prec PRE_INC 
    { $$ = newNode(NODE_PRE_INC, $2->line, NULL); linkNodes($$, $2); }
    | DEC unary_expression %prec PRE_DEC 
    { $$ = newNode(NODE_PRE_DEC, $2->line, NULL); linkNodes($$, $2); }
    | '-' expression %prec UMINUS
    { $$ = newNode(NODE_UMINUS, $2->line, NULL); linkNodes($$, $2); }
    | '!' expression
    { $$ = newNode(NODE_NOT, $2->line, NULL); linkNodes($$, $2); }
    ;

/* postfix_expression 规则 (不变) */
postfix_expression:
    factor
    { $$ = $1; }
    | postfix_expression '[' expression ']'
    {
      $$ = newNode(NODE_ARRAY_ACCESS, $1->line, NULL);
      linkNodes($$, $1);
      linkNodes($$, $3);
    }
    | postfix_expression '.' ID
    {
      $$ = newNode(NODE_MEMBER_ACCESS, $1->line, NULL);
      linkNodes($$, $1);
      linkNodes($$, newNode(NODE_ID, yylineno, $3));
    }
    | postfix_expression INC
    { $$ = newNode(NODE_POST_INC, $1->line, NULL); linkNodes($$, $1); }
    | postfix_expression DEC
    { $$ = newNode(NODE_POST_DEC, $1->line, NULL); linkNodes($$, $1); }
    ;

/* factor 规则 (不变) */
factor:
    '(' expression ')'
    { $$ = $2; } 
    | ID
    { $$ = newNode(NODE_ID, yylineno, $1); }
    | INT_LITERAL
    { $$ = newNode(NODE_INT_LITERAL, yylineno, $1); }
    | FLOAT_LITERAL
    { $$ = newNode(NODE_FLOAT_LITERAL, yylineno, $1); }
    | CHAR_LITERAL
    { $$ = newNode(NODE_CHAR_LITERAL, yylineno, $1); }
    | STRING_LITERAL
    { $$ = newNode(NODE_STRING_LITERAL, yylineno, $1); }
    ;

%%
/* * C 代码区 (底部) - (无修改)
 */

/* BISON 错误报告函数 */
int yyerror(const char *s) {
    fprintf(stderr, "Syntax Error at Line %d: %s\n", yylineno, s);
    return 0;
}

/* AST 工厂函数 */
AstNode* newNode(NodeType type, int line, char* value) {
    AstNode* node = (AstNode*)malloc(sizeof(AstNode));
    if (node == NULL) {
        fprintf(stderr, "Error: malloc failed in newNode\n");
        exit(1);
    }
    node->type = type;
    node->line = line;
    node->value = value;
    node->child = NULL;
    node->sibling = NULL;
    return node;
}

/* 连接节点 (兄弟链) */
void linkNodes(AstNode* parent, AstNode* child) {
    if (parent == NULL || child == NULL) return;
    
    AstNode* p = parent->child;
    if (p == NULL) {
        parent->child = child;
    } else {
        while (p->sibling != NULL) {
            p = p->sibling;
        }
        p->sibling = child;
    }
}

/* 递归显示 AST */
void displayAST(AstNode* node, int indent) {
    if (node == NULL) return;
    
    for(int i = 0; i < indent; i++) printf("  ");
    
    printf("%s", nodeTypeToString(node->type));
    
    if (node->type == NODE_ID || node->type == NODE_TYPE ||
        node->type == NODE_INT_LITERAL || node->type == NODE_FLOAT_LITERAL ||
        node->type == NODE_CHAR_LITERAL || node->type == NODE_STRING_LITERAL) {
        printf(" (Value: %s)", node->value);
    }
    
    printf(" [Line: %d]\n", node->line);

    AstNode* child = node->child;
    while (child != NULL) {
        displayAST(child, indent + 1);
        child = child->sibling;
    }
}

/* main 函数 (入口) */
int main(int argc, char **argv) {
    char* sourceFile = NULL;

    /* 解析命令行参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-no-ast") == 0) {
            showAST = 0;
        } else if (strcmp(argv[i], "-semantic") == 0 || strcmp(argv[i], "-s") == 0) {
            doSemanticAnalysis = 1;
        } else if (strcmp(argv[i], "-sym") == 0) {
            showSymbolTable = 1;
            doSemanticAnalysis = 1; /* 显示符号表需要先做语义分析 */
        } else if (strcmp(argv[i], "-ir") == 0) {
            generateIR = 1;
            showIR = 1;
        } else if (strcmp(argv[i], "-opt") == 0 || strcmp(argv[i], "-O") == 0) {
            optimizeCode = 1;
            generateIR = 1;  /* 优化需要先生成IR */
        } else if (strcmp(argv[i], "-mips") == 0) {
            generateIR = 1;         /* MIPS代码需要先生成IR */
            generateMIPS = 1;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                outputFile = argv[++i];
            } else {
                fprintf(stderr, "Error: -o requires an output filename.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options] <source_file>\n", argv[0]);
            printf("Options:\n");
            printf("  -no-ast      : 不显示抽象语法树\n");
            printf("  -semantic/-s : 执行语义分析和解释执行\n");
            printf("  -sym         : 显示符号表（自动启用语义分析）\n");
            printf("  -ir          : 生成并显示中间代码（三地址码）\n");
            printf("  -opt/-O      : 启用代码优化（常量折叠、死代码消除）\n");
            printf("  -mips        : 生成MIPS汇编代码\n");
            printf("  -o <file>    : 指定输出文件名（用于MIPS代码）\n");
            printf("  -help/-h     : 显示此帮助信息\n");
            return 0;
        } else if (argv[i][0] != '-') {
            sourceFile = argv[i];
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            fprintf(stderr, "Use -help for usage information.\n");
            return 1;
        }
    }

    if (!sourceFile) {
        fprintf(stderr, "Error: No source file specified.\n");
        fprintf(stderr, "Usage: %s [options] <source_file>\n", argv[0]);
        fprintf(stderr, "Use -help for more information.\n");
        return 1;
    }

    /* 打开源文件 */
    if (!(yyin = fopen(sourceFile, "r"))) {
        perror(sourceFile);
        return 1;
    }

    /* 语法分析 */
    printf("=== Parsing %s ===\n", sourceFile);
    yyparse();

    if (root == NULL) {
        fprintf(stderr, "Parsing failed, no AST generated.\n");
        fclose(yyin);
        return 1;
    }

    printf("Parsing completed successfully.\n");

    /* 显示AST（如果启用） */
    if (showAST) {
        printf("\n--- Abstract Syntax Tree (AST) ---\n");
        displayAST(root, 0);
        printf("----------------------------------\n");
    }

    /* 语义分析（如果启用） */
    if (doSemanticAnalysis) {
        SemanticContext* ctx = createSemanticContext(showSymbolTable);
        analyzeProgram(root, ctx);

        if (ctx->errorCount == 0) {
            printf("\nNo semantic errors found.\n");
        } else {
            printf("\nFound %d semantic error(s).\n", ctx->errorCount);
            destroySemanticContext(ctx);
            fclose(yyin);
            return 1;
        }

        destroySemanticContext(ctx);
    }

    /* 中间代码生成（如果启用） */
    IRContext* irCtx = NULL;
    if (generateIR) {
        irCtx = createIRContext(showIR);
        generateIRProgram(root, irCtx);

        /* 代码优化（如果启用） */
        if (optimizeCode) {
            optimizeIR(irCtx);
            if (showIR) {
                printf("\n--- Optimized IR Code ---\n");
                displayIRCode(irCtx);
                printf("-------------------------\n");
            }
        }
    }

    /* MIPS代码生成（如果启用） */
    if (generateMIPS && irCtx) {
        FILE* mipsOutput = stdout;

        if (outputFile) {
            mipsOutput = fopen(outputFile, "w");
            if (!mipsOutput) {
                perror(outputFile);
                destroyIRContext(irCtx);
                fclose(yyin);
                return 1;
            }
            printf("Generating MIPS code to file: %s\n", outputFile);
        } else {
            printf("\n========== MIPS Assembly Code ==========\n");
        }

        MIPSContext* mipsCtx = createMIPSContext(mipsOutput, true);
        generateMIPSCode(irCtx, mipsCtx);
        destroyMIPSContext(mipsCtx);

        if (outputFile && mipsOutput != stdout) {
            fclose(mipsOutput);
            printf("MIPS code written to: %s\n", outputFile);
        }
    }

    /* 清理 */
    if (irCtx) {
        destroyIRContext(irCtx);
    }

    fclose(yyin);
    return 0;
}


/* 辅助函数: NodeType 枚举转字符串 */
const char* nodeTypeToString(NodeType type) {
    switch(type) {
        case NODE_PROGRAM: return "PROGRAM";
        case NODE_STATEMENT_LIST: return "STATEMENT_LIST";
        case NODE_BLOCK: return "BLOCK";
        case NODE_DECLARATION_LIST: return "DECLARATION_LIST";
        case NODE_VAR_DECL: return "VAR_DECL";
        case NODE_ARRAY_DECL: return "ARRAY_DECL";
        case NODE_STRUCT_DECL: return "STRUCT_DECL";
        case NODE_STRUCT_DEF: return "STRUCT_DEF";
        case NODE_MEMBER_DECL: return "MEMBER_DECL";
        case NODE_TYPE: return "TYPE";

        case NODE_FUNC_DECL: return "FUNC_DECL";

        case NODE_IF_STMT: return "IF_STMT";
        case NODE_WHILE_STMT: return "WHILE_STMT";
        case NODE_FOR_STMT: return "FOR_STMT";
        case NODE_SWITCH_STMT: return "SWITCH_STMT";
        case NODE_CASE_STMT: return "CASE_STMT";
        case NODE_DEFAULT_STMT: return "DEFAULT_STMT";
        case NODE_ASSIGN_STMT: return "ASSIGN_STMT";
        case NODE_EXPRESSION_STMT: return "EXPRESSION_STMT";
        case NODE_BREAK: return "BREAK";
        case NODE_CONTINUE: return "CONTINUE";
        case NODE_ADD_ASSIGN: return "+=";
        case NODE_SUB_ASSIGN: return "-=";
        case NODE_MUL_ASSIGN: return "*=";
        case NODE_DIV_ASSIGN: return "/=";
        case NODE_ADD: return "+";
        case NODE_SUB: return "-";
        case NODE_MUL: return "*";
        case NODE_DIV: return "/";
        case NODE_EQ: return "==";
        case NODE_NEQ: return "!=";
        case NODE_LT: return "<";
        case NODE_GT: return ">";
        case NODE_LE: return "<=";
        case NODE_GE: return ">=";
        case NODE_PRE_INC: return "PRE_++";
        case NODE_PRE_DEC: return "PRE_--";
        case NODE_POST_INC: return "POST_++";
        case NODE_POST_DEC: return "POST_--";
        case NODE_UMINUS: return "Unary -";
        case NODE_NOT: return "!";
        case NODE_ARRAY_ACCESS: return "ARRAY_ACCESS";
        case NODE_MEMBER_ACCESS: return "MEMBER_ACCESS";
        case NODE_ID: return "ID";
        case NODE_INT_LITERAL: return "INT_LITERAL";
        case NODE_FLOAT_LITERAL: return "FLOAT_LITERAL";
        case NODE_CHAR_LITERAL: return "CHAR_LITERAL";
        case NODE_STRING_LITERAL: return "STRING_LITERAL";
        default: return "UNKNOWN_NODE";
    }
}