#ifndef AST_H
#define AST_H

#ifdef __cplusplus
extern "C" {
#endif

	typedef enum {
		NODE_PROGRAM,
		NODE_VAR_DECL, NODE_ASSIGN, NODE_IF, NODE_WHILE,
		NODE_BREAK, NODE_CONTINUE, NODE_BLOCK, NODE_EXPR_STMT,
		NODE_BINARY, NODE_UNARY, NODE_CALL, NODE_INDEX,
		NODE_ID, NODE_INT, NODE_STR, NODE_BOOL,
		NODE_FN_DEF, NODE_RETURN, NODE_PRINT
	} NodeType;

	typedef struct ASTNode {
		NodeType type;
		char* name;
		int int_val;
		struct ASTNode* left;
		struct ASTNode* right;
		struct ASTNode* next;
		struct ASTNode* cond;
		struct ASTNode* body;
		struct ASTNode* else_body;
		struct ASTNode* init;
		struct ASTNode* params;
		struct ASTNode* args;
		char* type_name;
		int array_size;
	} ASTNode;

	ASTNode* new_node(NodeType type);
	ASTNode* new_id_node(char* name);
	ASTNode* new_int_node(int val);
	ASTNode* new_str_node(char* s);
	ASTNode* new_bool_node(char* s);
	ASTNode* append_stmt(ASTNode* list, ASTNode* stmt);

	extern ASTNode* ast_root;

#ifdef __cplusplus
}
#endif

#endif