#include <ast.h>

AstNode ast_string(const char *str) {
	return (AstNode) { .tag = AST_VALUE, .value.type = VALUETYPE_STR, .value.as_str = str };
}

AstNode ast_param(ValueType type) {
	return (AstNode) { .tag = AST_PARAMETER, .param.type = type };
}

AstNode ast_function(const char *name, AstNode *params,
				void (*native)(AstNode *args),
				AstNode *body) {
	return (AstNode) {
		.tag = AST_FUNCTION,
		.func = {
			.symbol = name,
			.params = params,
			.native = native,
			.body   = body
		}
	};
}

AstNode ast_functioncall(const char *name, AstNode *args) {
	return (AstNode) {
		.tag = AST_FUNCTION_CALL,
		.funcall = {
			.symbol = name,
			.args = args
		}
	};
}
