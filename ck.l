%{
    /* C 代码区 */
    #include "ck.tab.h"  /* BISON 生成的头文件 */
    #include "def.h"
    
    /* yylval 是 BISON 用来传递 "语义值" 的变量 */
    extern YYSTYPE yylval; 
    
    /* * 注意: 'int yylineno = 1;' 已被移除。
     * Flex 会自动处理 yylineno 的定义和声明。
     */
%}

/* 定义区: 定义正则表达式的 "别名" */
DIGIT    [0-9]
ID       [a-zA-Z_][a-zA-Z_0-9]*
FLOAT    {DIGIT}+\.{DIGIT}+
INTEGER  {DIGIT}+
CHAR     \'([^'\\]|\\.)\'
STRING   \"([^"\\]|\\.)*\"

%%

[ \t]      { /* 忽略空白 */ }
\n         { yylineno++; }

"//".* { /* 忽略行注释 */ }
"/*"([^*]|(\*+[^*/]))*\*+"/" { /* 忽略块注释 */ }

"int"      { return INT; }
"float"    { return FLOAT_TYPE; }
"char"     { return CHAR_TYPE; }
"if"       { return IF; }
"else"     { return ELSE; }
"while"    { return WHILE; }
"for"      { return FOR; }
"switch"   { return SWITCH; }
"case"     { return CASE; }
"default"  { return DEFAULT; }
"break"    { return BREAK; }
"continue" { return CONTINUE; }
"struct"   { return STRUCT; }

"++"       { return INC; }
"--"       { return DEC; }
"+="       { return ADD_ASSIGN; }
"-="       { return SUB_ASSIGN; }
"*="       { return MUL_ASSIGN; }
"/="       { return DIV_ASSIGN; }
"=="       { return EQ; }
"!="       { return NEQ; }
">="       { return GE; }
"<="       { return LE; }

"+"|"-"|"*"|"/"|"="|">"|"<"|"!"|"("|")"|"{"|"}"|"["|"]"|";"|","|":"|"." { return yytext[0]; }

{ID}       { yylval.strVal = strdup(yytext); return ID; }
{INTEGER}  { yylval.strVal = strdup(yytext); return INT_LITERAL; }
{FLOAT}    { yylval.strVal = strdup(yytext); return FLOAT_LITERAL; }
{CHAR}     { yylval.strVal = strdup(yytext); return CHAR_LITERAL; }
{STRING}   { yylval.strVal = strdup(yytext); return STRING_LITERAL; }

.          { fprintf(stderr, "Line %d: Illegal character '%s'\n", yylineno, yytext); }

%%
/* C 代码区 (文件末尾) */

/* BISON 需要这个函数 */
int yywrap() {
    return 1;
}