// semantic.cpp
#include "Semantic.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstdlib>

using namespace std;

enum BaseType { TY_I32, TY_I16, TY_STR, TY_BOOL, TY_VOID, TY_ERROR };

struct Type {
	BaseType base;
	int array_size;
	Type(BaseType b = TY_ERROR, int arr = 0) : base(b), array_size(arr) {}
	bool operator==(const Type& other) const {
		return base == other.base && array_size == other.array_size;
	}
	bool isArray() const { return array_size > 0; }
};

struct SymbolInfo {
	string name;
	Type type;
	bool is_initialized;
	bool is_used;
	bool is_function;
	vector<Type> param_types;
	Type return_type;
	SymbolInfo() : is_initialized(false), is_used(false), is_function(false) {}
};

class Scope {
public:
	Scope* parent;
	map<string, SymbolInfo*> symbols;
	Scope(Scope* p) : parent(p) {}
	~Scope() {
		for (auto& kv : symbols) delete kv.second;
	}
	SymbolInfo* lookup(const string& name) {
		auto it = symbols.find(name);
		if (it != symbols.end()) return it->second;
		if (parent) return parent->lookup(name);
		return nullptr;
	}
	bool define(const string& name, SymbolInfo* info) {
		if (symbols.find(name) != symbols.end()) return false;
		symbols[name] = info;
		return true;
	}
};

static Scope* current_scope = nullptr;
static SymbolInfo* current_function = nullptr;
static int loop_depth = 0;
static bool has_error = false;

static void error(const string& msg) {
	cerr << "Error: " << msg << endl;
	has_error = true;
}
static void warning(const string& msg) {
	cerr << "Warning: " << msg << endl;
}

static BaseType type_name_to_base(const string& s) {
	if (s == "i32") return TY_I32;
	if (s == "i16") return TY_I16;
	if (s == "str") return TY_STR;
	if (s == "bool") return TY_BOOL;
	return TY_ERROR;
}

static Type var_decl_to_type(ASTNode* node) {
	BaseType bt = type_name_to_base(node->type_name);
	return Type(bt, node->array_size);
}

static Type visit_expr(ASTNode* node);

static void push_scope() {
	current_scope = new Scope(current_scope);
}
static void pop_scope() {
	for (auto& kv : current_scope->symbols) {
		SymbolInfo* info = kv.second;
		if (!info->is_used) {
			warning("Unused variable '" + info->name + "'");
		}
	}
	Scope* old = current_scope;
	current_scope = current_scope->parent;
	delete old;
}

static bool intFitsType(int value, BaseType target) {
	if (target == TY_I32) return true;
	if (target == TY_I16) return value >= -32768 && value <= 32767;
	if (target == TY_BOOL) return value == 0 || value == 1;
	return false;
}

static bool canConvert(Type from, Type to, ASTNode* fromNode = nullptr) {
	if (from == to) return true;
	if (from.isArray() || to.isArray()) return false;

	if (to.base == TY_I32) {
		if (from.base == TY_I16 || from.base == TY_BOOL) return true;
	}
	if (to.base == TY_I16) {
		if (from.base == TY_BOOL) return true;
	}
	if (fromNode && fromNode->type == NODE_INT) {
		if (to.base == TY_I16 && from.base == TY_I32 && intFitsType(fromNode->int_val, TY_I16)) return true;
		if (to.base == TY_BOOL && from.base == TY_I32 && intFitsType(fromNode->int_val, TY_BOOL)) return true;
	}
	return false;
}

static Type get_lvalue_type(ASTNode* node) {
	if (!node) return Type(TY_ERROR);
	if (node->type == NODE_ID) {
		SymbolInfo* sym = current_scope->lookup(node->name);
		if (!sym) {
			error("Undeclared identifier '" + string(node->name) + "'");
			return Type(TY_ERROR);
		}
		sym->is_used = true;
		return sym->type;
	}
	else if (node->type == NODE_INDEX) {
		Type baseType = get_lvalue_type(node->left);
		if (baseType.base == TY_ERROR) return Type(TY_ERROR);
		if (!baseType.isArray()) {
			error("Indexing non-array type");
			return Type(TY_ERROR);
		}
		Type indexType = visit_expr(node->right);
		if (indexType.base != TY_ERROR &&
			indexType.base != TY_I32 && indexType.base != TY_I16 && indexType.base != TY_BOOL) {
			error("Array index must be integer");
		}
		return Type(baseType.base, 0);
	}
	else {
		error("Invalid lvalue expression");
		return Type(TY_ERROR);
	}
}

static Type visit_expr(ASTNode* node) {
	if (!node) return Type(TY_ERROR);
	switch (node->type) {
	case NODE_INT:
		return Type(TY_I32);
	case NODE_STR:
		return Type(TY_STR);
	case NODE_BOOL:
		return Type(TY_BOOL);
	case NODE_ID: {
		SymbolInfo* sym = current_scope->lookup(node->name);
		if (!sym) {
			error("Undeclared identifier '" + string(node->name) + "'");
			return Type(TY_ERROR);
		}
		sym->is_used = true;
		if (!sym->is_initialized) {
			error("Variable '" + string(node->name) + "' used before initialization");
		}
		if (sym->type.isArray()) {
			error("Array '" + string(node->name) + "' used as value");
			return Type(TY_ERROR);
		}
		return sym->type;
	}
	case NODE_BINARY: {
		string op = node->name;
		if (op == "[]") {
			if (!node->left) return Type(TY_ERROR);
			ASTNode* elem = node->left;
			Type elemType = visit_expr(elem);
			if (elemType.base == TY_ERROR) return Type(TY_ERROR);
			int count = 1;
			elem = elem->next;
			while (elem) {
				Type t = visit_expr(elem);
				if (t.base == TY_ERROR) return Type(TY_ERROR);
				if (!(t == elemType)) {
					if (canConvert(t, elemType) || canConvert(elemType, t)) {
						if (elemType.base == TY_I16 && t.base == TY_I32) elemType = t;
						else if (elemType.base == TY_BOOL && t.base != TY_BOOL) elemType = t;
					}
					else {
						error("Inconsistent element types in array literal");
						return Type(TY_ERROR);
					}
				}
				elem = elem->next;
				count++;
			}
			return Type(elemType.base, count);
		}

		Type left = visit_expr(node->left);
		Type right = visit_expr(node->right);
		if (left.base == TY_ERROR || right.base == TY_ERROR) return Type(TY_ERROR);

		if (op == "+") {
			if (left.base == TY_STR && right.base == TY_STR) return Type(TY_STR);
			return Type(TY_I32);
		}
		else if (op == "-" || op == "*" || op == "/" || op == "%") {
			return Type(TY_I32);
		}
		else if (op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=") {
			if (left.base == TY_STR && right.base == TY_STR) return Type(TY_BOOL);
			if ((left.base == TY_I32 || left.base == TY_I16 || left.base == TY_BOOL) &&
				(right.base == TY_I32 || right.base == TY_I16 || right.base == TY_BOOL))
				return Type(TY_BOOL);
			error("Type mismatch in comparison");
			return Type(TY_ERROR);
		}
		else if (op == "&&" || op == "||") {
			if ((left.base == TY_BOOL || left.base == TY_I32 || left.base == TY_I16) &&
				(right.base == TY_BOOL || right.base == TY_I32 || right.base == TY_I16))
				return Type(TY_BOOL);
			error("Logical operators require bool or integer operands");
			return Type(TY_ERROR);
		}
		else if (op == "<<" || op == ">>" || op == "&" || op == "|" || op == "^") {
			return Type(TY_I32);
		}
		error("Unknown binary operator");
		return Type(TY_ERROR);
	}
	case NODE_UNARY: {
		string op = node->name;
		Type operand = visit_expr(node->left);
		if (op == "-") {
			if (operand.base == TY_I32 || operand.base == TY_I16 || operand.base == TY_BOOL)
				return Type(TY_I32);
			error("Unary minus requires integer operand");
			return Type(TY_ERROR);
		}
		else if (op == "!") {
			if (operand.base == TY_BOOL || operand.base == TY_I32 || operand.base == TY_I16)
				return Type(TY_BOOL);
			error("Logical NOT requires bool or integer operand");
			return Type(TY_ERROR);
		}
		error("Unknown unary operator");
		return Type(TY_ERROR);
	}
	case NODE_CALL: {
		SymbolInfo* sym = current_scope->lookup(node->name);
		if (!sym || !sym->is_function) {
			error("Undeclared function '" + string(node->name) + "'");
			return Type(TY_ERROR);
		}
		sym->is_used = true;
		ASTNode* arg = node->args;
		int idx = 0;
		while (arg && idx < (int)sym->param_types.size()) {
			Type arg_type = visit_expr(arg);
			if (arg_type.base != TY_ERROR && !canConvert(arg_type, sym->param_types[idx], arg)) {
				error("Argument type mismatch in call to '" + string(node->name) + "'");
			}
			arg = arg->next;
			idx++;
		}
		if (arg || idx < (int)sym->param_types.size()) {
			error("Incorrect number of arguments in call to '" + string(node->name) + "'");
		}
		return sym->return_type;
	}
	case NODE_INDEX: {
		Type baseType = get_lvalue_type(node->left);
		if (baseType.base == TY_ERROR) return Type(TY_ERROR);
		if (!baseType.isArray()) {
			error("Indexing non-array type");
			return Type(TY_ERROR);
		}
		return Type(baseType.base, 0);
	}
	default:
		error("Unexpected expression node type");
		return Type(TY_ERROR);
	}
}

static void visit_stmt(ASTNode* node) {
	if (!node) return;
	switch (node->type) {
	case NODE_VAR_DECL: {
		Type var_type = var_decl_to_type(node);
		if (current_scope->symbols.find(node->name) != current_scope->symbols.end()) {
			error("Variable '" + string(node->name) + "' already declared in this scope");
			break;
		}
		SymbolInfo* info = new SymbolInfo();
		info->name = node->name;
		info->type = var_type;
		info->is_initialized = (node->init != nullptr);
		info->is_used = false;
		info->is_function = false;
		current_scope->define(node->name, info);
		if (node->init) {
			Type init_type = visit_expr(node->init);
			if (init_type.base != TY_ERROR) {
				if (!canConvert(init_type, var_type, node->init)) {
					error("Type mismatch in initialization of '" + string(node->name) + "'");
				}
				if (var_type.isArray() && init_type.isArray()) {
					if (var_type.array_size != init_type.array_size) {
						error("Array size mismatch in initialization of '" + string(node->name) + "'");
					}
				}
			}
		}
		break;
	}
	case NODE_ASSIGN: {
		if (node->left->type == NODE_ID) {
			SymbolInfo* sym = current_scope->lookup(node->left->name);
			if (!sym) {
				error("Assignment to undeclared variable '" + string(node->left->name) + "'");
				break;
			}
			sym->is_used = true;
			if (sym->type.isArray()) {
				error("Cannot assign to array variable '" + string(node->left->name) + "'");
				break;
			}
			Type rhs = visit_expr(node->right);
			if (rhs.base != TY_ERROR && !canConvert(rhs, sym->type, node->right)) {
				error("Type mismatch in assignment to '" + string(node->left->name) + "'");
			}
			sym->is_initialized = true;
		}
		else if (node->left->type == NODE_INDEX) {
			Type lhs_type = get_lvalue_type(node->left);
			if (lhs_type.base == TY_ERROR) break;
			Type rhs = visit_expr(node->right);
			if (rhs.base != TY_ERROR && !canConvert(rhs, lhs_type, node->right)) {
				error("Type mismatch in array element assignment");
			}
		}
		else {
			error("Invalid left-hand side in assignment");
		}
		break;
	}
	case NODE_IF:
		visit_expr(node->cond);
		visit_stmt(node->body);
		if (node->else_body) visit_stmt(node->else_body);
		break;
	case NODE_WHILE: {
		visit_expr(node->cond);
		loop_depth++;
		visit_stmt(node->body);
		loop_depth--;
		break;
	}
	case NODE_BREAK:
		if (loop_depth == 0) error("break statement outside loop");
		break;
	case NODE_CONTINUE:
		if (loop_depth == 0) error("continue statement outside loop");
		break;
	case NODE_RETURN: {
		if (!current_function) {
			error("return statement outside function");
		}
		else {
			Type ret = visit_expr(node->left);
			if (ret.base != TY_ERROR && !canConvert(ret, current_function->return_type, node->left)) {
				error("Return type mismatch");
			}
		}
		break;
	}
	case NODE_PRINT:
		visit_expr(node->left);
		break;
	case NODE_EXPR_STMT:
		visit_expr(node->left);
		break;
	case NODE_BLOCK:
		push_scope();
		{
			ASTNode* s = node->body;
			while (s) { visit_stmt(s); s = s->next; }
		}
		pop_scope();
		break;
	case NODE_FN_DEF: {
		Type ret_type(type_name_to_base(node->type_name));
		SymbolInfo* func = new SymbolInfo();
		func->name = node->name;
		func->is_function = true;
		func->return_type = ret_type;
		ASTNode* param = node->params;
		while (param) {
			if (param->type == NODE_VAR_DECL) {
				func->param_types.push_back(var_decl_to_type(param));
			}
			param = param->next;
		}
		if (!current_scope->define(node->name, func)) {
			error("Function '" + string(node->name) + "' already defined");
			delete func;
			break;
		}
		push_scope();
		param = node->params;
		while (param) {
			if (param->type == NODE_VAR_DECL) {
				SymbolInfo* pinfo = new SymbolInfo();
				pinfo->name = param->name;
				pinfo->type = var_decl_to_type(param);
				pinfo->is_initialized = true;
				pinfo->is_used = false;
				current_scope->define(param->name, pinfo);
			}
			param = param->next;
		}
		SymbolInfo* old_func = current_function;
		current_function = func;
		visit_stmt(node->body);
		current_function = old_func;
		pop_scope();
		break;
	}
	default:;
	}
}

bool SemanticAnalyzer::analyze(ASTNode* root) {
	if (!root) return false;
	current_scope = new Scope(nullptr);
	current_function = nullptr;
	loop_depth = 0;
	has_error = false;
	ASTNode* s = root->next;
	while (s) {
		visit_stmt(s);
		s = s->next;
	}
	for (auto& kv : current_scope->symbols) {
		if (!kv.second->is_used && !kv.second->is_function) {
			warning("Unused global variable '" + kv.first + "'");
		}
	}
	delete current_scope;
	current_scope = nullptr;
	return !has_error;
}