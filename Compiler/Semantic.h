#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "Ast.h"

class SemanticAnalyzer {
public:
	static bool analyze(ASTNode* root);
};

#endif