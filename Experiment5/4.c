#include <stdio.h>
#include <stdlib.h>

typedef char AtomType;

typedef enum {
    ATOM,
    LIST
} ElemTag;

typedef struct GLNode {
    ElemTag tag;
    union {
        AtomType atom;
        struct {
            struct GLNode *hp;
            struct GLNode *tp;
        } ptr;
    } un;
} GLNode, *GList;

static int parse_error = 0;  

void DestroyGList(GList L);
GList CopyGList(GList L);
int GListDepth(GList L);
void PrintGList(GList L);

static GList NewNode(ElemTag tag)
{
    GList p = (GList)malloc(sizeof(GLNode));

    if (p == NULL) {
        fprintf(stderr, "错误：内存分配失败。\n");
        exit(1);
    }
    p->tag = tag;
    p->un.ptr.hp = NULL;
    p->un.ptr.tp = NULL;
    return p;
}

GList NewAtom(AtomType c)
{
    GList p = NewNode(ATOM);

    p->un.atom = c;
    return p;
}

GList NewList(GList hp, GList tp)
{
    GList p = NewNode(LIST);

    p->un.ptr.hp = hp;
    p->un.ptr.tp = tp;
    return p;
}

static void SkipSpaces(const char **s)
{
    while (**s == ' ' || **s == '\t' || **s == '\n')
        (*s)++;
}

static GList ParseElem(const char **s);

static GList ParseList(const char **s)
{
    GList head, cur, node;

    (*s)++;                        
    SkipSpaces(s);
    if (**s == ')') {
        (*s)++;
        return NULL;           
    }

    head = NewList(ParseElem(s), NULL);
    cur = head;
    SkipSpaces(s);
    while (**s == ',') {
        (*s)++;
        node = NewList(ParseElem(s), NULL);
        cur->un.ptr.tp = node;
        cur = node;
        SkipSpaces(s);
    }

    if (**s != ')') {             
        parse_error = 1;
        return head;
    }
    (*s)++;
    return head;
}

static GList ParseElem(const char **s)
{
    AtomType c;

    SkipSpaces(s);
    if (**s == '(')
        return ParseList(s);
    if (**s == '\0' || **s == ',' || **s == ')') {
        parse_error = 1;
        return NULL;
    }
    c = **s;
    (*s)++;
    return NewAtom(c);
}

GList ParseString(const char *s)
{
    const char *p = s;
    GList L;

    parse_error = 0;
    SkipSpaces(&p);
    if (*p != '(') {
        fprintf(stderr, "错误：广义表必须以 '(' 开头：%s\n", s);
        return NULL;
    }
    L = ParseList(&p);
    SkipSpaces(&p);
    if (*p != '\0')
        parse_error = 1;

    if (parse_error) {
        fprintf(stderr, "错误：广义表格式不正确：%s\n", s);
        DestroyGList(L);
        return NULL;
    }
    return L;
}

GList CopyGList(GList L)
{
    GList T;

    if (L == NULL)
        return NULL;             
    T = NewNode(L->tag);
    if (L->tag == ATOM) {
        T->un.atom = L->un.atom;
    } else {
        T->un.ptr.hp = CopyGList(L->un.ptr.hp);
        T->un.ptr.tp = CopyGList(L->un.ptr.tp);
    }
    return T;
}

int GListDepth(GList L)
{
    int max = 0, dep;
    GList p;

    if (L == NULL)
        return 1;
    if (L->tag == ATOM)
        return 0;

    for (p = L; p != NULL; p = p->un.ptr.tp) {
        dep = GListDepth(p->un.ptr.hp);
        if (dep > max)
            max = dep;
    }
    return max + 1;
}

void PrintGList(GList L)
{
    GList p;

    if (L == NULL) {              
        printf("()");
        return;
    }
    if (L->tag == ATOM) {
        printf("%c", L->un.atom);
        return;
    }

    printf("(");
    for (p = L; p != NULL; p = p->un.ptr.tp) {
        if (p->un.ptr.hp == NULL)
            printf("()");        
        else
            PrintGList(p->un.ptr.hp);
        if (p->un.ptr.tp != NULL)
            printf(",");
    }
    printf(")");
}

void DestroyGList(GList L)
{
    if (L == NULL)
        return;
    if (L->tag == LIST) {
        DestroyGList(L->un.ptr.hp);
        DestroyGList(L->un.ptr.tp);
    }
    free(L);
}

GList BuildList(GList elems[], int n)
{
    GList head = NULL, cur = NULL, node;
    int k;

    for (k = 0; k < n; k++) {
        node = NewList(elems[k], NULL);
        if (head == NULL)
            head = node;
        else
            cur->un.ptr.tp = node;
        cur = node;
    }
    return head;
}

int main(void)
{
    GList A, B, C, D, B2;
    GList elems[4];

    A = ParseString("()");
    B = ParseString("(a,(b,c,d))");
    C = ParseString("(e)");

    elems[0] = CopyGList(A);
    elems[1] = CopyGList(B);
    elems[2] = CopyGList(C);
    elems[3] = NewAtom('f');
    D = BuildList(elems, 4);

    printf("创建的广义表：\n");
    printf("A = "); PrintGList(A); printf("\n");
    printf("B = "); PrintGList(B); printf("\n");
    printf("C = "); PrintGList(C); printf("\n");
    printf("D = "); PrintGList(D); printf("   （即 (A,B,C,f)）\n\n");

    B2 = CopyGList(B);
    printf("(1) 复制广义表 B：\n");
    printf("    B  = "); PrintGList(B);
    printf("，深度 = %d\n", GListDepth(B));
    printf("    B' = "); PrintGList(B2);
    printf("，深度 = %d\n\n", GListDepth(B2));

    printf("(2) 广义表 D 的深度 = %d\n", GListDepth(D));
    printf("    （A 的深度为 %d，B 的深度为 %d，C 的深度为 %d）\n",
           GListDepth(A), GListDepth(B), GListDepth(C));

    DestroyGList(A);
    DestroyGList(B);
    DestroyGList(C);
    DestroyGList(D);
    DestroyGList(B2);
    return 0;
}
