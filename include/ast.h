#pragma once

// AST module
typedef struct AstNode AstNode;

typedef enum {
	AST_INVALID,
	AST_FUNCTION,
	AST_FUNCTION_CALL,
	AST_VALUE,
	AST_PARAMETER
} AstTag;

typedef struct {
	const char *symbol;
	AstNode *args;
}  AstFunctionCall;

typedef enum { VALUETYPE_INT32, VALUETYPE_UINT32, VALUETYPE_STR } ValueType;
typedef struct {
	ValueType type;
} AstParameter;

typedef struct {
	ValueType type;
	union {
		int as_int32;
		unsigned as_uint32;
		const char *as_str;
	};
} AstValue;

typedef struct {
	const char *symbol;
	AstNode *params;
	AstNode *body;
} AstFunction;

struct AstNode {
	AstTag tag;
	union {
		AstValue value;
		AstFunction func;
		AstFunctionCall funcall;
		AstParameter param;
	};
	AstNode *next;
};

// Utils for node building (builder.c)
AstNode ast_string(const char *);
AstNode ast_param(ValueType type);
AstNode ast_function(const char *name, AstNode *params, AstNode *body);
AstNode ast_functioncall(const char *name, AstNode *args);

// Rendering utilities (renderer.c)
void ast_render_to_console(AstNode);
// Experimental assembly stuff (backend / x86_64 / assembly.c)
void ast_print_assembler_experimental(AstNode);

// "Interpret" the AST (evaluator.c)
void ast_evaluate(AstNode);

static inline unsigned ast_count_nodes(AstNode *linkedlist) {
	if (!linkedlist) return 0;
	unsigned count = 1;
	while ((linkedlist = linkedlist->next)) count++;
	return count;
}
