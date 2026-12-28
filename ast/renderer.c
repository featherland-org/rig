#include <ast.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * The goal is to get the AST to look something like this:
 * -------------------------------------------------------
 *
 * TranslationUnitDecl 0x55a1b2c00008 <<invalid sloc>> <invalid sloc>
 * |-... (built-in compiler typedefs and declarations omitted) ...
 * `-FunctionDecl 0x55a1b2c4ab50 <test.cpp:1:1, line:3:1> line:1:5 add 'int (int, int)'
 * |-ParmVarDecl 0x55a1b2c4aa10 <col:9, col:13> col:13 used a 'int'
 * |-ParmVarDecl 0x55a1b2c4aa90 <col:16, col:20> col:20 used b 'int'
 * `-CompoundStmt 0x55a1b2c4ad08 <col:23, line:3:1>
 * `-ReturnStmt 0x55a1b2c4acf8 <line:2:3, col:14>
 *     `-BinaryOperator 0x55a1b2c4acd8 <col:10, col:14> 'int' '+'
 *     |-ImplicitCastExpr 0x55a1b2c4aca8 <col:10> 'int' <LValueToRValue>
 *     | `-DeclRefExpr 0x55a1b2c4ac68 <col:10> 'int' lvalue ParmVar 0x55a1b2c4aa10 'a' 'int'
 *     `-ImplicitCastExpr 0x55a1b2c4acc0 <col:14> 'int' <LValueToRValue>
 *         `-DeclRefExpr 0x55a1b2c4ac88 <col:14> 'int' lvalue ParmVar 0x55a1b2c4aa90 'b' 'int'
 */
static void ast_render(AstNode node, unsigned nest);

void ast_render_to_console(AstNode tree) {
	puts("TranslationUnitDecl");
	ast_render(tree, 0);
}

static inline void ast_functioncall_render(AstFunctionCall call, unsigned nest) {
	if (!call.symbol) {
		fputs("error: Malformed AST: Function does not have a name", stderr);
		exit(1);
	}
	printf("FunctionCall(%s)\n", call.symbol);
	if (call.args) ast_render(*call.args, nest + 1);
}

static inline void ast_functiondecl_render(AstFunction func, unsigned nest) {
	if (!func.symbol) {
		fputs("error: Malformed AST: Function does not have a name", stderr);
		exit(1);
	}
	printf("FunctionDecl(%s)", func.symbol);
	if (func.native) printf(" <native code>");
	if (func.params) printf(", %d parameters", ast_count_nodes(func.params));
	printf("\n");

	if (func.body) ast_render(*func.body, nest + 1);
}

static inline void ast_value_render(AstValue val, unsigned nest) {
	(void) nest;
	switch (val.type) {
	case VALUETYPE_STR:    printf("String(\"%s\")\n", val.as_str); break;
	case VALUETYPE_INT32:  printf("Integer(%d) <32 bits>\n", val.as_int32); break;
	case VALUETYPE_UINT32: printf("Integer(%d) <unsigned> <32 bits>\n", val.as_int32); break;
	default:               printf("Value(%p) <raw pointer>\n", &val); break;
	}
}

static void ast_render(AstNode node, unsigned nest) {
	for (unsigned i = 0; i < nest; i++) printf("   ");

	printf("`--");
	switch (node.tag) {
	case AST_VALUE:
		ast_value_render(node.value, nest);
		break;
	case AST_FUNCTION:
		ast_functiondecl_render(node.func, nest);
		break;
	case AST_FUNCTION_CALL:
		ast_functioncall_render(node.funcall, nest);
		break;
	case AST_INVALID:
	case AST_PARAMETER:
	default:
		printf("Unknown <id:%d>\n", node.tag);
	}

	if (node.next) ast_render(*node.next, nest);
}
