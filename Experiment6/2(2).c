#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct CNode {         
    int child;
    struct CNode *next;
} CNode;

typedef struct {
    char data;
    int parent;                 
    CNode *firstChild;         
} PTNode;

typedef struct {
    PTNode node[MAX];
    int n, root;
} PCTree;

void InitTree(PCTree *T) { T->n = 0; T->root = -1; }

int AddNode(PCTree *T, char d, int p) {
    int i = T->n++;
    CNode *s, **q;
    T->node[i].data = d;
    T->node[i].parent = p;
    T->node[i].firstChild = NULL;
    if (p < 0) T->root = i;
    else {
        s = (CNode *)malloc(sizeof(CNode));
        s->child = i; s->next = NULL;
        q = &T->node[p].firstChild;
        while (*q) q = &(*q)->next;  
        *q = s;
    }
    return i;
}

void PrintTree(PCTree *T) {
    int i; CNode *p;
    printf("下标  data  parent  孩子\n");
    for (i = 0; i < T->n; i++) {
        printf("%3d %5c %6d    ", i, T->node[i].data, T->node[i].parent);
        for (p = T->node[i].firstChild; p; p = p->next)
            printf("%c ", T->node[p->child].data);
        putchar('\n');
    }
}

void PreOrder(PCTree *T, int r) {
    CNode *p;
    if (r < 0) return;
    printf("%c ", T->node[r].data);
    for (p = T->node[r].firstChild; p; p = p->next) PreOrder(T, p->child);
}

void InOrder(PCTree *T, int r) { 
    CNode *p;
    if (r < 0) return;
    p = T->node[r].firstChild;
    if (!p) { printf("%c ", T->node[r].data); return; }
    InOrder(T, p->child);
    printf("%c ", T->node[r].data);
    for (p = p->next; p; p = p->next) InOrder(T, p->child);
}

void PostOrder(PCTree *T, int r) {
    CNode *p;
    if (r < 0) return;
    for (p = T->node[r].firstChild; p; p = p->next) PostOrder(T, p->child);
    printf("%c ", T->node[r].data);
}

int main(void) {
    PCTree T;
    InitTree(&T);
    AddNode(&T, 'A', -1);                                
    AddNode(&T, 'B', 0);  AddNode(&T, 'C', 0);           
    AddNode(&T, 'D', 1);  AddNode(&T, 'E', 1);          
    AddNode(&T, 'F', 2);                               
    AddNode(&T, 'G', 4);  AddNode(&T, 'H', 4);  AddNode(&T, 'I', 4); 
    PrintTree(&T);
    printf("先序: "); PreOrder(&T, T.root);  putchar('\n');
    printf("中序: "); InOrder(&T, T.root);   putchar('\n');
    printf("后序: "); PostOrder(&T, T.root); putchar('\n');
    return 0;
}