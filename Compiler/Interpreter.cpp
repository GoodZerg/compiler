#include "Interpreter.h"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <cstdlib>

using namespace std;

Environment* Interpreter::global_env = nullptr;
Environment* Interpreter::current_env = nullptr;
ofstream Interpreter::log;
int Interpreter::tick = 0;
map<string, ASTNode*> Interpreter::functions;

string Interpreter::describe_node(ASTNode* node) {
	if (!node) return "null";
	switch (node->type) {
	case NODE_INT: return "Int " + to_string(node->int_val);
	case NODE_STR: return "Str \"" + string(node->name) + "\"";
	case NODE_BOOL: return "Bool " + string(node->name);
	case NODE_ID: return "ID " + string(node->name);
	case NODE_BINARY:
		if (string(node->name) == "[]") return "ArrayLit";
		return "Binary " + string(node->name);
	case NODE_UNARY:
		return "Unary " + string(node->name);
	case NODE_INDEX: return "Index";
	case NODE_CALL: return "Call " + string(node->name);
	default: return "NodeType " + to_string(node->type);
	}
}

Value& Interpreter::get_lvalue_ref(ASTNode* node) {
	log_state("GetLValue " + describe_node(node));
	if (node->type == NODE_ID) {
		return current_env->getRef(node->name);
	}
	else if (node->type == NODE_INDEX) {
		Value& arr = get_lvalue_ref(node->left);
		if (arr.type != Value::Type::ARRAY)
			throw runtime_error("Indexing non-array type");
		int idx = eval_expr(node->right).toInt();
		if (idx < 0 || idx >= (int)arr.array_val.size())
			throw runtime_error("Array index out of bounds");
		return arr.array_val[idx];
	}
	throw runtime_error("Invalid lvalue");
}

Value Interpreter::eval_expr(ASTNode* node) {
	if (!node) return Value();
	log_state("Eval " + describe_node(node));
	switch (node->type) {
	case NODE_INT:
		return Value(node->int_val);
	case NODE_STR:
		return Value(string(node->name));
	case NODE_BOOL:
		return Value(string(node->name) == "true");
	case NODE_ID:
		return current_env->get(node->name);
	case NODE_BINARY: {
		string op = node->name;
		if (op == "[]") {
			vector<Value> elems;
			ASTNode* elem = node->left;
			while (elem) {
				elems.push_back(eval_expr(elem));
				elem = elem->next;
			}
			return Value(elems);
		}
		if (op == "&&") {
			Value left = eval_expr(node->left);
			if (!left.toBool()) return Value(false);
			Value right = eval_expr(node->right);
			return Value(right.toBool());
		}
		if (op == "||") {
			Value left = eval_expr(node->left);
			if (left.toBool()) return Value(true);
			Value right = eval_expr(node->right);
			return Value(right.toBool());
		}
		Value left = eval_expr(node->left);
		Value right = eval_expr(node->right);
		if (op == "+") {
			if (left.type == Value::Type::STR && right.type == Value::Type::STR)
				return Value(left.str_val + right.str_val);
			return Value(left.toInt() + right.toInt());
		}
		else if (op == "-") return Value(left.toInt() - right.toInt());
		else if (op == "*") return Value(left.toInt() * right.toInt());
		else if (op == "/") {
			int r = right.toInt();
			if (r == 0) throw runtime_error("Division by zero");
			return Value(left.toInt() / r);
		}
		else if (op == "%") {
			int r = right.toInt();
			if (r == 0) throw runtime_error("Modulo by zero");
			return Value(left.toInt() % r);
		}
		else if (op == "<") return Value(left.toInt() < right.toInt());
		else if (op == ">") return Value(left.toInt() > right.toInt());
		else if (op == "<=") return Value(left.toInt() <= right.toInt());
		else if (op == ">=") return Value(left.toInt() >= right.toInt());
		else if (op == "==") {
			if (left.type != right.type) return Value(false);
			if (left.type == Value::Type::I32) return Value(left.i32_val == right.i32_val);
			if (left.type == Value::Type::I16) return Value(left.i16_val == right.i16_val);
			if (left.type == Value::Type::STR) return Value(left.str_val == right.str_val);
			if (left.type == Value::Type::BOOL) return Value(left.bool_val == right.bool_val);
			return Value(false);
		}
		else if (op == "!=") {
			if (left.type != right.type) return Value(true);
			if (left.type == Value::Type::I32) return Value(left.i32_val != right.i32_val);
			if (left.type == Value::Type::I16) return Value(left.i16_val != right.i16_val);
			if (left.type == Value::Type::STR) return Value(left.str_val != right.str_val);
			if (left.type == Value::Type::BOOL) return Value(left.bool_val != right.bool_val);
			return Value(true);
		}
		else if (op == "&") return Value(left.toInt() & right.toInt());
		else if (op == "|") return Value(left.toInt() | right.toInt());
		else if (op == "^") return Value(left.toInt() ^ right.toInt());
		else if (op == "<<") return Value(left.toInt() << right.toInt());
		else if (op == ">>") return Value(left.toInt() >> right.toInt());
		throw runtime_error("Unknown binary operator: " + op);
	}
	case NODE_UNARY: {
		string op = node->name;
		Value operand = eval_expr(node->left);
		if (op == "-") return Value(-operand.toInt());
		if (op == "!") return Value(!operand.toBool());
		throw runtime_error("Unknown unary operator");
	}
	case NODE_INDEX: {
		Value arr = eval_expr(node->left);
		if (arr.type != Value::Type::ARRAY)
			throw runtime_error("Indexing non-array");
		int idx = eval_expr(node->right).toInt();
		if (idx < 0 || idx >= (int)arr.array_val.size())
			throw runtime_error("Array index out of bounds");
		return arr.array_val[idx];
	}
	case NODE_CALL: {
		string fname = node->name;
		auto it = functions.find(fname);
		if (it == functions.end())
			throw runtime_error("Function '" + fname + "' not defined");
		ASTNode* fnode = it->second;
		vector<Value> args;
		ASTNode* arg = node->args;
		while (arg) {
			args.push_back(eval_expr(arg));
			arg = arg->next;
		}
		Environment* call_env = new Environment(global_env, fname);
		ASTNode* param = fnode->params;
		for (size_t i = 0; i < args.size() && param; ++i) {
			if (param->type == NODE_VAR_DECL) {
				call_env->vars[param->name] = args[i];
			}
			param = param->next;
		}
		Environment* prev_env = current_env;
		current_env = call_env;
		Value ret_val;
		try {
			exec_stmt(fnode->body);
		}
		catch (ReturnValue& rv) {
			ret_val = *rv.value;
			delete rv.value;
		}
		current_env = prev_env;
		delete call_env;
		return ret_val;
	}
	default:
		throw runtime_error("Unexpected expression node type");
	}
}

void Interpreter::exec_stmt(ASTNode* node) {
	if (!node) return;
	string action;
	switch (node->type) {
	case NODE_VAR_DECL: action = "VarDecl " + string(node->name); break;
	case NODE_ASSIGN: action = "Assign"; break;
	case NODE_IF: action = "If"; break;
	case NODE_WHILE: action = "While"; break;
	case NODE_BREAK: action = "Break"; break;
	case NODE_CONTINUE: action = "Continue"; break;
	case NODE_RETURN: action = "Return"; break;
	case NODE_PRINT: action = "Print"; break;
	case NODE_EXPR_STMT: action = "ExprStmt"; break;
	case NODE_BLOCK: action = "Block"; break;
	case NODE_FN_DEF: action = "FnDef " + string(node->name); break;
	default: action = "Unknown"; break;
	}
	log_state(action);

	switch (node->type) {
	case NODE_VAR_DECL: {
		string tname = node->type_name;
		Value init_val;
		if (tname == "i32") init_val = Value(0);
		else if (tname == "i16") init_val = Value((short)0);
		else if (tname == "str") init_val = Value(string(""));
		else if (tname == "bool") init_val = Value(false);
		if (node->array_size > 0) {
			vector<Value> arr(node->array_size, init_val);
			init_val = Value(arr);
		}
		if (node->init) {
			init_val = eval_expr(node->init);
		}
		current_env->vars[node->name] = init_val;
		break;
	}
	case NODE_ASSIGN: {
		if (node->left->type == NODE_ID) {
			Value& lhs = current_env->getRef(node->left->name);
			lhs = eval_expr(node->right);
		}
		else if (node->left->type == NODE_INDEX) {
			Value& arr = get_lvalue_ref(node->left->left);
			int idx = eval_expr(node->left->right).toInt();
			if (idx < 0 || idx >= (int)arr.array_val.size())
				throw runtime_error("Array index out of bounds");
			arr.array_val[idx] = eval_expr(node->right);
		}
		else {
			throw runtime_error("Invalid assignment target");
		}
		break;
	}
	case NODE_IF: {
		if (eval_expr(node->cond).toBool())
			exec_stmt(node->body);
		else if (node->else_body)
			exec_stmt(node->else_body);
		break;
	}
	case NODE_WHILE: {
		while (eval_expr(node->cond).toBool()) {
			try {
				exec_stmt(node->body);
			}
			catch (BreakException&) {
				break;
			}
			catch (ContinueException&) {
				continue;
			}
		}
		break;
	}
	case NODE_BREAK:
		throw BreakException();
	case NODE_CONTINUE:
		throw ContinueException();
	case NODE_RETURN: {
		Value* ret = new Value(eval_expr(node->left));
		throw ReturnValue(ret);
	}
	case NODE_PRINT: {
		Value v = eval_expr(node->left);
		cout << v.toString() << endl;
		break;
	}
	case NODE_EXPR_STMT:
		eval_expr(node->left);
		break;
	case NODE_BLOCK: {
		Environment* block_env = new Environment(current_env, current_env->func_name);
		current_env = block_env;
		ASTNode* s = node->body;
		while (s) {
			exec_stmt(s);
			s = s->next;
		}
		current_env = current_env->parent;
		delete block_env;
		break;
	}
	case NODE_FN_DEF: {
		functions[node->name] = node;
		break;
	}
	default:;
	}
}

string Interpreter::stack_trace() {
	stringstream ss;
	Environment* env = current_env;
	while (env) {
		string fname = env->func_name.empty() ? "global" : env->func_name;
		string dump = env->dump();
		ss << "[" << fname << " (" << dump << ")] ";
		env = env->parent;
	}
	return ss.str();
}

void Interpreter::log_state(const string& action) {
	tick++;
	log << "Tick " << tick << ": " << action << endl;
	log << "  Stack: " << stack_trace() << endl;
	log << "-------------------------------" << endl;
}

void Interpreter::interpret(ASTNode* root) {
	if (!root) return;
	log.open("log_interp.txt");
	if (!log.is_open()) {
		cerr << "Cannot open log_interp.txt" << endl;
		return;
	}
	global_env = new Environment(nullptr, "global");
	current_env = global_env;
	functions.clear();
	ASTNode* stmt = root->next;
	while (stmt) {
		exec_stmt(stmt);
		stmt = stmt->next;
	}
	delete global_env;
	global_env = nullptr;
	current_env = nullptr;
	log.close();
	cout << "Interpretation finished." << endl;
}