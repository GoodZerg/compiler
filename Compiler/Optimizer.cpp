// optimizer.cpp
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)
#define strdup _strdup

#include "Optimizer.h"
#include <fstream>
#include <string>
#include <cstring>
#include <stdexcept>

static void free_ast(ASTNode* node) {
	if (!node) return;
	switch (node->type) {
	case NODE_PROGRAM:
	case NODE_BLOCK:
	case NODE_FN_DEF:
		free_ast(node->body);
		break;
	case NODE_IF:
		free_ast(node->cond);
		free_ast(node->body);
		free_ast(node->else_body);
		break;
	case NODE_WHILE:
		free_ast(node->cond);
		free_ast(node->body);
		break;
	case NODE_VAR_DECL:
		free_ast(node->init);
		break;
	case NODE_ASSIGN:
		free_ast(node->left);
		free_ast(node->right);
		break;
	case NODE_EXPR_STMT:
		free_ast(node->left);
		break;
	case NODE_RETURN:
		free_ast(node->left);
		break;
	case NODE_PRINT:
		free_ast(node->left);
		break;
	case NODE_BINARY:
		free_ast(node->left);
		free_ast(node->right);
		break;
	case NODE_UNARY:
		free_ast(node->left);
		break;
	case NODE_CALL:
		free_ast(node->args);
		break;
	case NODE_INDEX:
		free_ast(node->left);
		free_ast(node->right);
		break;
	case NODE_ID:
	case NODE_INT:
	case NODE_STR:
	case NODE_BOOL:
		break;
	case NODE_BREAK:
	case NODE_CONTINUE:
		break;
	}
	free(node->name);
	free(node->type_name);
	free(node);
}

static ASTNode* eval_const_binary(ASTNode* left, ASTNode* right, const char* op) {
	if (!left || !right) return nullptr;
	if ((left->type != NODE_INT && left->type != NODE_BOOL && left->type != NODE_STR) ||
		(right->type != NODE_INT && right->type != NODE_BOOL && right->type != NODE_STR))
		return nullptr;

	if (strcmp(op, "+") == 0 && left->type == NODE_STR && right->type == NODE_STR) {
		std::string res = std::string(left->name) + right->name;
		ASTNode* n = new_node(NODE_STR);
		n->name = strdup(res.c_str());
		return n;
	}

	int lv = 0, rv = 0;
	if (left->type == NODE_INT) lv = left->int_val;
	else if (left->type == NODE_BOOL) lv = (strcmp(left->name, "true") == 0) ? 1 : 0;
	else return nullptr;

	if (right->type == NODE_INT) rv = right->int_val;
	else if (right->type == NODE_BOOL) rv = (strcmp(right->name, "true") == 0) ? 1 : 0;
	else return nullptr;

	int res_int = 0;
	bool res_bool = false;

	if (strcmp(op, "+") == 0) res_int = lv + rv;
	else if (strcmp(op, "-") == 0) res_int = lv - rv;
	else if (strcmp(op, "*") == 0) res_int = lv * rv;
	else if (strcmp(op, "/") == 0) {
		if (rv == 0) return nullptr;
		res_int = lv / rv;
	}
	else if (strcmp(op, "%") == 0) {
		if (rv == 0) return nullptr;
		res_int = lv % rv;
	}
	else if (strcmp(op, "<") == 0) res_bool = (lv < rv);
	else if (strcmp(op, ">") == 0) res_bool = (lv > rv);
	else if (strcmp(op, "<=") == 0) res_bool = (lv <= rv);
	else if (strcmp(op, ">=") == 0) res_bool = (lv >= rv);
	else if (strcmp(op, "==") == 0) res_bool = (lv == rv);
	else if (strcmp(op, "!=") == 0) res_bool = (lv != rv);
	else if (strcmp(op, "&&") == 0) res_bool = (lv && rv);
	else if (strcmp(op, "||") == 0) res_bool = (lv || rv);
	else if (strcmp(op, "&") == 0) res_int = lv & rv;
	else if (strcmp(op, "|") == 0) res_int = lv | rv;
	else if (strcmp(op, "^") == 0) res_int = lv ^ rv;
	else if (strcmp(op, "<<") == 0) res_int = lv << rv;
	else if (strcmp(op, ">>") == 0) res_int = lv >> rv;
	else return nullptr;

	if (strchr("<>!=&|^~", op[0]) != nullptr || strcmp(op, "&&") == 0 || strcmp(op, "||") == 0) {
		ASTNode* n = new_node(NODE_BOOL);
		n->name = strdup(res_bool ? "true" : "false");
		return n;
	}
	else {
		ASTNode* n = new_node(NODE_INT);
		n->int_val = res_int;
		return n;
	}
}

static ASTNode* opt_stmt_list(ASTNode* list);

static ASTNode* opt_expr(ASTNode* node) {
	if (!node) return nullptr;
	switch (node->type) {
	case NODE_INT:
	case NODE_STR:
	case NODE_BOOL:
	case NODE_ID:
		return node;
	case NODE_BINARY: {
		if (strcmp(node->name, "[]") == 0) {
			ASTNode* elem = node->left;
			ASTNode* prev = nullptr;
			while (elem) {
				ASTNode* opt = opt_expr(elem);
				if (prev) prev->next = opt;
				else node->left = opt;
				prev = opt;
				elem = elem->next;
			}
			return node;
		}
		node->left = opt_expr(node->left);
		node->right = opt_expr(node->right);
		ASTNode* folded = eval_const_binary(node->left, node->right, node->name);
		if (folded) {
			free_ast(node);
			return folded;
		}
		return node;
	}
	case NODE_UNARY: {
		node->left = opt_expr(node->left);
		if (strcmp(node->name, "-") == 0 && node->left->type == NODE_INT) {
			ASTNode* n = new_node(NODE_INT);
			n->int_val = -node->left->int_val;
			free_ast(node);
			return n;
		}
		else if (strcmp(node->name, "!") == 0 && node->left->type == NODE_BOOL) {
			bool val = (strcmp(node->left->name, "true") == 0);
			ASTNode* n = new_node(NODE_BOOL);
			n->name = strdup(val ? "false" : "true");
			free_ast(node);
			return n;
		}
		return node;
	}
	case NODE_INDEX: {
		node->left = opt_expr(node->left);
		node->right = opt_expr(node->right);
		return node;
	}
	case NODE_CALL: {
		ASTNode* arg = node->args;
		ASTNode* prev = nullptr;
		while (arg) {
			ASTNode* opt = opt_expr(arg);
			if (prev) prev->next = opt;
			else node->args = opt;
			prev = opt;
			arg = arg->next;
		}
		return node;
	}
	default:
		return node;
	}
}

static ASTNode* opt_stmt(ASTNode* node) {
	if (!node) return nullptr;
	switch (node->type) {
	case NODE_VAR_DECL:
		node->init = opt_expr(node->init);
		return node;
	case NODE_ASSIGN:
		node->left = opt_expr(node->left);
		node->right = opt_expr(node->right);
		return node;
	case NODE_IF:
		node->cond = opt_expr(node->cond);
		node->body = opt_stmt(node->body);
		if (node->else_body) node->else_body = opt_stmt(node->else_body);
		if (node->cond->type == NODE_BOOL) {
			bool cond = (strcmp(node->cond->name, "true") == 0);
			free_ast(node->cond);
			if (cond) {
				ASTNode* body = node->body;
				free(node->else_body);
				free(node);
				return body;
			}
			else {
				ASTNode* else_body = node->else_body;
				free_ast(node->body);
				free(node);
				return else_body;
			}
		}
		return node;
	case NODE_WHILE:
		node->cond = opt_expr(node->cond);
		node->body = opt_stmt(node->body);
		if (node->cond->type == NODE_BOOL && strcmp(node->cond->name, "false") == 0) {
			free_ast(node->cond);
			free_ast(node->body);
			free(node);
			return nullptr;
		}
		return node;
	case NODE_BREAK:
	case NODE_CONTINUE:
		return node;
	case NODE_RETURN:
		node->left = opt_expr(node->left);
		return node;
	case NODE_PRINT:
		node->left = opt_expr(node->left);
		return node;
	case NODE_EXPR_STMT:
		node->left = opt_expr(node->left);
		return node;
	case NODE_BLOCK:
		node->body = opt_stmt_list(node->body);
		if (!node->body) {
			free(node);
			return nullptr;
		}
		return node;
	case NODE_FN_DEF:
		node->body = opt_stmt(node->body);
		return node;
	default:
		return node;
	}
}

static ASTNode* opt_stmt_list(ASTNode* list) {
	if (!list) return nullptr;
	ASTNode* new_head = nullptr;
	ASTNode* new_tail = nullptr;
	bool unreachable = false;
	while (list) {
		if (unreachable) {
			free_ast(list);
			list = list->next;
			continue;
		}
		ASTNode* current = list;
		list = list->next;
		current->next = nullptr;
		ASTNode* opt = opt_stmt(current);
		if (opt) {
			if (!new_head) new_head = opt;
			else new_tail->next = opt;
			new_tail = opt;
			if (opt->type == NODE_RETURN || opt->type == NODE_BREAK || opt->type == NODE_CONTINUE)
				unreachable = true;
		}
	}
	return new_head;
}

ASTNode* Optimizer::optimize(ASTNode* root) {
	if (!root || root->type != NODE_PROGRAM) return root;
	root->next = opt_stmt_list(root->next);
	return root;
}

static void print_indent(std::ofstream& out, int level) {
	for (int i = 0; i < level; ++i) out << "  ";
}

static void print_ast(std::ofstream& out, ASTNode* node, int level);
static void print_ast_list(std::ofstream& out, ASTNode* list, int level) {
	while (list) {
		print_ast(out, list, level);
		list = list->next;
	}
}

static void print_ast(std::ofstream& out, ASTNode* node, int level) {
	if (!node) return;
	print_indent(out, level);
	switch (node->type) {
	case NODE_PROGRAM:
		out << "Program\n";
		print_ast_list(out, node->next, level + 1);
		break;
	case NODE_VAR_DECL:
		out << "VarDecl: " << node->name << " : " << node->type_name;
		if (node->array_size > 0) out << "[" << node->array_size << "]";
		if (node->init) {
			out << " =\n";
			print_ast(out, node->init, level + 1);
		}
		else out << "\n";
		break;
	case NODE_ASSIGN:
		out << "Assign:\n";
		print_indent(out, level + 1); out << "lhs:\n";
		print_ast(out, node->left, level + 2);
		print_indent(out, level + 1); out << "rhs:\n";
		print_ast(out, node->right, level + 2);
		break;
	case NODE_IF:
		out << "If:\n";
		print_indent(out, level + 1); out << "cond:\n";
		print_ast(out, node->cond, level + 2);
		print_indent(out, level + 1); out << "then:\n";
		print_ast(out, node->body, level + 2);
		if (node->else_body) {
			print_indent(out, level + 1); out << "else:\n";
			print_ast(out, node->else_body, level + 2);
		}
		break;
	case NODE_WHILE:
		out << "While:\n";
		print_indent(out, level + 1); out << "cond:\n";
		print_ast(out, node->cond, level + 2);
		print_indent(out, level + 1); out << "body:\n";
		print_ast(out, node->body, level + 2);
		break;
	case NODE_BREAK:
		out << "Break\n"; break;
	case NODE_CONTINUE:
		out << "Continue\n"; break;
	case NODE_BLOCK:
		out << "Block\n";
		print_ast_list(out, node->body, level + 1);
		break;
	case NODE_EXPR_STMT:
		out << "ExprStmt:\n";
		print_ast(out, node->left, level + 1);
		break;
	case NODE_BINARY:
		out << "BinaryOp: '" << node->name[0] << "'\n";
		print_ast(out, node->left, level + 1);
		print_ast(out, node->right, level + 1);
		break;
	case NODE_UNARY:
		out << "UnaryOp: '" << node->name[0] << "'\n";
		print_ast(out, node->left, level + 1);
		break;
	case NODE_CALL:
		out << "Call: " << node->name << "\n";
		print_ast_list(out, node->args, level + 1);
		break;
	case NODE_INDEX:
		out << "Index:\n";
		print_ast(out, node->left, level + 1);
		print_ast(out, node->right, level + 1);
		break;
	case NODE_ID:
		out << "Id: " << node->name << "\n"; break;
	case NODE_INT:
		out << "Int: " << node->int_val << "\n"; break;
	case NODE_STR:
		out << "String: \"" << node->name << "\"\n"; break;
	case NODE_BOOL:
		out << "Bool: " << node->name << "\n"; break;
	case NODE_FN_DEF:
		out << "FnDef: " << node->name << "\n";
		print_indent(out, level + 1); out << "params:\n";
		print_ast_list(out, node->params, level + 2);
		print_indent(out, level + 1); out << "return_type: " << node->type_name << "\n";
		print_indent(out, level + 1); out << "body:\n";
		print_ast(out, node->body, level + 2);
		break;
	case NODE_RETURN:
		out << "Return:\n";
		if (node->left) print_ast(out, node->left, level + 1);
		break;
	case NODE_PRINT:
		out << "Print:\n";
		print_ast(out, node->left, level + 1);
		break;
	}
}

void print_optimized_ast(const std::string& filename, ASTNode* root) {
	std::ofstream out(filename);
	if (out.is_open()) {
		print_ast(out, root, 0);
		out.close();
	}
}