#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data[4];              
    struct Node *left, *right;
} Node;

static Node *make_node(const char *s) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { fprintf(stderr, "malloc failed\n"); exit(1); }
    snprintf(p->data, sizeof(p->data), "%s", s);
    p->left = p->right = NULL;
    return p;
}

static Node *build_tree(void) {
    Node *root = make_node("-");
    root->left  = make_node("+");
    root->right = make_node("/");

    root->left->left  = make_node("a");
    root->left->right = make_node("*");
    root->left->right->left  = make_node("b");
    root->left->right->right = make_node("-");
    root->left->right->right->left  = make_node("c");
    root->left->right->right->right = make_node("d");

    root->right->left  = make_node("e");
    root->right->right = make_node("f");
    return root;
}

static void visit(const Node *p) { printf("%s ", p->data); }

void preorder(const Node *p) {
    if (!p) return;
    visit(p);
    preorder(p->left);
    preorder(p->right);
}

void inorder(const Node *p) {
    if (!p) return;
    inorder(p->left);
    visit(p);
    inorder(p->right);
}

void postorder(const Node *p) {
    if (!p) return;
    postorder(p->left);
    postorder(p->right);
    visit(p);
}

void inorder_expr(const Node *p) {
    if (!p) return;
    int is_op = (p->left != NULL || p->right != NULL);
    if (is_op) printf("(");
    inorder_expr(p->left);
    printf("%s", p->data);
    inorder_expr(p->right);
    if (is_op) printf(")");
}

static void free_tree(Node *p) {
    if (!p) return;
    free_tree(p->left);
    free_tree(p->right);
    free(p);
}

int main(void) {
    Node *root = build_tree();

    printf("先序遍历: "); preorder(root);   printf("\n");
    printf("中序遍历: "); inorder(root);    printf("\n");
    printf("后序遍历: "); postorder(root);  printf("\n");
    printf("中缀表达式(带括号): "); inorder_expr(root); printf("\n");

    free_tree(root);
    return 0;
}