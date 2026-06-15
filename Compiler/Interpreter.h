// interpreter.h
#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "Ast.h"

#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <stdexcept>
#include <sstream>

class Value;

class ReturnValue : public std::exception {
public:
	Value* value;
	ReturnValue(Value* v) : value(v) {}
};

class BreakException : public std::exception {};
class ContinueException : public std::exception {};

class Value {
public:
	enum class Type { I32, I16, STR, BOOL, ARRAY, VOID };
	Type type;
	int i32_val = 0;
	short i16_val = 0;
	std::string str_val;
	bool bool_val = false;
	std::vector<Value> array_val;

	Value() : type(Type::VOID) {}
	explicit Value(int v) : type(Type::I32), i32_val(v) {}
	explicit Value(short v) : type(Type::I16), i16_val(v) {}
	explicit Value(const std::string& v) : type(Type::STR), str_val(v) {}
	explicit Value(bool v) : type(Type::BOOL), bool_val(v) {}
	explicit Value(const std::vector<Value>& v) : type(Type::ARRAY), array_val(v) {}

	std::string toString() const {
		switch (type) {
		case Type::I32: return std::to_string(i32_val);
		case Type::I16: return std::to_string(i16_val);
		case Type::STR: return str_val;
		case Type::BOOL: return bool_val ? "true" : "false";
		case Type::ARRAY: {
			std::string s = "[";
			for (size_t i = 0; i < array_val.size(); ++i) {
				if (i) s += ", ";
				s += array_val[i].toString();
			}
			s += "]";
			return s;
		}
		case Type::VOID: return "void";
		}
		return "?";
	}

	int toInt() const {
		if (type == Type::I32) return i32_val;
		if (type == Type::I16) return i16_val;
		if (type == Type::BOOL) return bool_val ? 1 : 0;
		throw std::runtime_error("Cannot convert to int");
	}

	bool toBool() const {
		if (type == Type::BOOL) return bool_val;
		if (type == Type::I32) return i32_val != 0;
		if (type == Type::I16) return i16_val != 0;
		throw std::runtime_error("Cannot convert to bool");
	}
};

class Environment {
public:
	Environment* parent;
	std::map<std::string, Value> vars;
	std::string func_name;

	Environment(Environment* p = nullptr, const std::string& name = "")
		: parent(p), func_name(name) {}

	Value get(const std::string& name) const {
		auto it = vars.find(name);
		if (it != vars.end()) return it->second;
		if (parent) return parent->get(name);
		throw std::runtime_error("Variable '" + name + "' not found");
	}

	Value& getRef(const std::string& name) {
		auto it = vars.find(name);
		if (it != vars.end()) return it->second;
		if (parent) return parent->getRef(name);
		throw std::runtime_error("Variable '" + name + "' not found");
	}

	void set(const std::string& name, const Value& val) {
		auto it = vars.find(name);
		if (it != vars.end()) {
			it->second = val;
			return;
		}
		if (parent) {
			parent->set(name, val);
			return;
		}
		throw std::runtime_error("Cannot assign to undeclared variable '" + name + "'");
	}

	std::string dump() const {
		std::stringstream ss;
		for (const auto& kv : vars) {
			if (ss.tellp() > 0) ss << ", ";
			ss << kv.first << "=" << kv.second.toString();
		}
		return ss.str();
	}
};

class Interpreter {
public:
	static void interpret(ASTNode* root);
private:
	static Environment* global_env;
	static Environment* current_env;
	static std::ofstream log;
	static int tick;
	static std::map<std::string, ASTNode*> functions;

	static Value eval_expr(ASTNode* node);
	static void exec_stmt(ASTNode* node);
	static Value& get_lvalue_ref(ASTNode* node);
	static void log_state(const std::string& action);
	static std::string stack_trace();
	static std::string describe_node(ASTNode* node);
};

#endif