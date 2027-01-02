#include <ast.h>
#include <stdio.h>
#include <stringhash.h>

typedef enum {
	RAX, RBX, RCX, RDX,
	RSI, RDI, RSP, RBP,
	R8,  R9,  R10, R11,
	R12, R13, R14, R15
} register_t;

static void compile_value(AstValue val) {
	switch (val.type) {
	case VALUETYPE_STR:
		printf(".S%llX:\n", hash_string(val.as_str));
		printf("\t.string\t\"%s\"\n", val.as_str);
		break;
	default:
		puts("\t; internal compiler error: Feature not supported yet, wait a few revisions.");
	}
}

static const char *get_reg_name(register_t reg) {
	switch (reg) {
	case RAX: return "rax";
	case RBX: return "rbx";
	case RCX: return "rcx";
	case RDX: return "rdx";
	case RSI: return "rsi";
	case RDI: return "rdi";
	case RSP: return "rsp";
	case RBP: return "rbp";
	case R8:  return "r8";
	case R9:  return "r9";
	case R10: return "r10";
	case R11: return "r11";
	case R12: return "r12";
	case R13: return "r13";
	case R14: return "r14";
	case R15: return "r15";
	default: return "<invalid register>";
	}
}

static const char *eval_node(AstNode node) {
	if (node.tag == AST_VALUE && node.value.type == VALUETYPE_STR) goto fastpath;
	return "(empty)\" ; internal compiler error: unevaluable node. The compiler got \"tired";
fastpath:
	if (!node.value.as_str)
		return "(null)\" ; internal compiler error: null string. I think we \"messed up";
	return node.value.as_str;
}

static void compile_funcall(AstFunctionCall funcall) {
	// System V AMD64 convention
	const register_t ORDER[] = { RDI, RSI, RDX, RCX, R8, R9 };

	if (!funcall.args) goto fastpath;

	AstNode *arg = funcall.args;
	int reg_count = 0;
	do {
		if (reg_count > sizeof(ORDER) / sizeof(register_t)) {
			puts("; internal compiler error: exceeded argument count, couldn't assign register.");
		}
		compile_value(arg->value);
		const char *reg_name = get_reg_name(ORDER[reg_count]);
		printf ("\tlea\t%s, [rip + .S%llX]\n", reg_name, hash_string(arg->value.as_str));
		reg_count++;
	} while ((arg = arg->next));

fastpath:
	printf("\tcall\t\"%s\"\n", funcall.symbol);
}

static void compile_func(AstFunction func) {
	printf(".globl %s\n%s:\n", func.symbol, func.symbol);
	puts("\tpush\trax");
	AstNode *statement = func.body;
	if (!statement) goto fastpath;
	do { ast_print_assembler_experimental(*statement); }
		while ((statement = statement->next));

fastpath:
	puts("\txor\teax, eax");
	puts("\tpop\trdx");
	puts("\tret");
}

void ast_print_assembler_experimental(AstNode node) {
	switch (node.tag) {
	case AST_VALUE:
		compile_value(node.value);
		break;
	case AST_FUNCTION_CALL:
		compile_funcall(node.funcall);
		break;
	case AST_INVALID:
		puts("; internal compiler error: invalid abstract syntax tree node found.");
	case AST_FUNCTION:
		if (!node.func.body) break;
		compile_func(node.func);
	case AST_PARAMETER:
	default:
		break;
	}
	if (node.next) ast_print_assembler_experimental(*node.next);
}
