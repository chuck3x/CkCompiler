# Makefile for CkCompiler

CC = gcc
CFLAGS = -Wall -g
BISON = bison
FLEX = flex

# 生成文件
PARSER_C = ck.tab.c
PARSER_H = ck.tab.h
LEXER_C = lex.yy.c

# 源文件
PARSER_Y = ck.y
LEXER_L = ck.l
SEMANTIC_C = semantic.c
IRCODE_C = ircode.c
MIPS_C = mips.c

# 目标文件
TARGET = ckc

# 所有目标
all: $(TARGET)

# 生成词法分析器
$(LEXER_C): $(LEXER_L)
	$(FLEX) $(LEXER_L)

# 生成语法分析器
$(PARSER_C) $(PARSER_H): $(PARSER_Y)
	$(BISON) -d $(PARSER_Y)

# 编译最终程序
$(TARGET): $(PARSER_C) $(LEXER_C) $(SEMANTIC_C) $(IRCODE_C) $(MIPS_C)
	$(CC) $(CFLAGS) -o $(TARGET) $(PARSER_C) $(LEXER_C) $(SEMANTIC_C) $(IRCODE_C) $(MIPS_C)

# 清理生成文件
clean:
	rm -f $(TARGET) $(PARSER_C) $(PARSER_H) $(LEXER_C) *.o *.s *.asm

# 测试（仅语法分析）
test: $(TARGET)
	./$(TARGET) test.ck

# 测试语义分析
test-semantic: $(TARGET)
	./$(TARGET) -semantic test.ck

# 测试语义分析并显示符号表
test-sym: $(TARGET)
	./$(TARGET) -sym test.ck

# 测试中间代码生成
test-ir: $(TARGET)
	./$(TARGET) -no-ast -ir test.ck

# 测试MIPS代码生成
test-mips: $(TARGET)
	./$(TARGET) -no-ast -mips test.ck

# 生成MIPS代码到文件
test-mips-file: $(TARGET)
	./$(TARGET) -no-ast -mips -o test.asm test.ck

# 完整测试（综合程序）
test-comprehensive: $(TARGET)
	./$(TARGET) -no-ast -mips -o comprehensive.asm test_comprehensive.ck
	@echo "Generated comprehensive.asm"

# 帮助
help:
	./$(TARGET) -help

.PHONY: all clean test test-semantic test-sym test-ir test-mips test-mips-file test-comprehensive help
