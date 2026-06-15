// optimizer.h
#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "Ast.h"
#include <string>

class Optimizer {
public:
	static ASTNode* optimize(ASTNode* root);
};

void print_optimized_ast(const std::string& filename, ASTNode* root);

#endif