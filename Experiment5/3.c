#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 1000  
#define MAXRC   100   

typedef int ElemType;

typedef struct OLNodeTag {
    int i, j;                
    ElemType e;              
    struct OLNodeTag *right;  
    struct OLNodeTag *down;   
} OLNode, *OLink;

/* 稀疏矩阵的十字链表 */
typedef struct {
    OLink *rhead;             /* 行头指针数组，rhead[i] 指向第 i 行第一个结点 */
    OLink *chead;             /* 列头指针数组，chead[j] 指向第 j 列第一个结点 */
    int mu, nu, tu;           /* 行数、列数、非零元素个数 */
} CrossList;

void DestroyCrossList(CrossList *M);

/* 为十字链表分配行、列头指针数组，并初始化为空 */
int InitCrossList(CrossList *M, int mu, int nu)
{
    M->mu = mu;
    M->nu = nu;
    M->tu = 0;
    M->rhead = (OLink *)calloc((size_t)mu + 1, sizeof(OLink));
    M->chead = (OLink *)calloc((size_t)nu + 1, sizeof(OLink));
    if (M->rhead == NULL || M->chead == NULL) {
        free(M->rhead);
        free(M->chead);
        M->rhead = NULL;
        M->chead = NULL;
        M->mu = M->nu = 0;
        return 0;
    }
    return 1;
}

/*
 * 在十字链表中插入一个非零元素 (i, j, e)：
 * 行链表按列号升序，列链表按行号升序。
 * 返回值：1 成功；0 该位置已有非零元素；-1 内存分配失败
 */
int InsertNode(CrossList *M, int i, int j, ElemType e)
{
    OLNode *p, *q;

    p = (OLNode *)malloc(sizeof(OLNode));
    if (p == NULL)
        return -1;
    p->i = i;
    p->j = j;
    p->e = e;

    /* 1. 插入第 i 行链表（按列号升序） */
    if (M->rhead[i] == NULL || j < M->rhead[i]->j) {
        p->right = M->rhead[i];
        M->rhead[i] = p;
    } else {
        q = M->rhead[i];
        while (q->right != NULL && q->right->j < j)
            q = q->right;
        if (q->j == j || (q->right != NULL && q->right->j == j)) {
            free(p);
            return 0;             /* (i, j) 已经存在 */
        }
        p->right = q->right;
        q->right = p;
    }

    /* 2. 插入第 j 列链表（按行号升序） */
    if (M->chead[j] == NULL || i < M->chead[j]->i) {
        p->down = M->chead[j];
        M->chead[j] = p;
    } else {
        q = M->chead[j];
        while (q->down != NULL && q->down->i < i)
            q = q->down;
        p->down = q->down;
        q->down = p;
    }

    M->tu++;
    return 1;
}

/*
 * 从标准输入创建十字链表：
 *   第一行：mu nu tu
 *   随后 tu 行：i j e（下标从 1 开始）
 * 返回值：1 成功；0 未读到数据（EOF）；-1 输入有误
 */
int CreateCrossList(CrossList *M)
{
    int m, n, t, k, i, j, e, ret;

    if (scanf("%d%d%d", &m, &n, &t) != 3)
        return 0;
    if (m < 0 || n < 0 || m > MAXRC || n > MAXRC || t < 0 || t > MAXSIZE) {
        fprintf(stderr, "错误：矩阵规模超出了允许范围。\n");
        return -1;
    }
    if (!InitCrossList(M, m, n)) {
        fprintf(stderr, "错误：内存分配失败。\n");
        return -1;
    }

    for (k = 0; k < t; k++) {
        if (scanf("%d%d%d", &i, &j, &e) != 3) {
            fprintf(stderr, "错误：三元组数据不完整。\n");
            DestroyCrossList(M);
            return -1;
        }
        if (i < 1 || i > m || j < 1 || j > n) {
            fprintf(stderr, "错误：第 %d 个三元组的下标越界。\n", k + 1);
            DestroyCrossList(M);
            return -1;
        }
        ret = InsertNode(M, i, j, e);
        if (ret == 0) {
            fprintf(stderr, "错误：位置 (%d, %d) 重复输入。\n", i, j);
            DestroyCrossList(M);
            return -1;
        }
        if (ret < 0) {
            fprintf(stderr, "错误：内存分配失败。\n");
            DestroyCrossList(M);
            return -1;
        }
    }
    return 1;
}

/* 按行遍历十字链表，输出所有非零元素 */
void PrintByRow(const char *title, CrossList *M)
{
    int r;
    OLNode *p;

    printf("%s：%d 行 %d 列，共 %d 个非零元素\n", title, M->mu, M->nu, M->tu);
    printf("%6s%6s%8s\n", "行", "列", "值");
    for (r = 1; r <= M->mu; r++)
        for (p = M->rhead[r]; p != NULL; p = p->right)
            printf("%6d%6d%8d\n", p->i, p->j, p->e);
    printf("\n");
}

/* 按列遍历十字链表，用于验证列链表是否正确建立 */
void PrintByColumn(const char *title, CrossList *M)
{
    int c;
    OLNode *p;

    printf("%s：\n", title);
    printf("%6s%6s%8s\n", "行", "列", "值");
    for (c = 1; c <= M->nu; c++)
        for (p = M->chead[c]; p != NULL; p = p->down)
            printf("%6d%6d%8d\n", p->i, p->j, p->e);
    printf("\n");
}

/* 按普通矩阵形式输出，便于观察结果 */
void PrintMatrix(const char *title, CrossList *M)
{
    static int a[MAXRC][MAXRC];
    int r, c;
    OLNode *p;

    for (r = 0; r < M->mu; r++)
        for (c = 0; c < M->nu; c++)
            a[r][c] = 0;
    for (r = 1; r <= M->mu; r++)
        for (p = M->rhead[r]; p != NULL; p = p->right)
            a[p->i - 1][p->j - 1] = p->e;

    printf("%s：\n", title);
    for (r = 0; r < M->mu; r++) {
        for (c = 0; c < M->nu; c++)
            printf("%6d", a[r][c]);
        printf("\n");
    }
    printf("\n");
}

/* 释放十字链表全部结点和头指针数组 */
void DestroyCrossList(CrossList *M)
{
    int r;
    OLNode *p, *tmp;

    if (M->rhead != NULL) {
        /* 每个结点只挂在一条行链表中，按行释放即可，不会重复释放 */
        for (r = 1; r <= M->mu; r++) {
            p = M->rhead[r];
            while (p != NULL) {
                tmp = p->right;
                free(p);
                p = tmp;
            }
        }
    }
    free(M->rhead);
    free(M->chead);
    M->rhead = NULL;
    M->chead = NULL;
    M->mu = M->nu = M->tu = 0;
}

/* 没有输入时使用的示例矩阵 */
void SetDemo(CrossList *M)
{
    InitCrossList(M, 3, 4);
    InsertNode(M, 1, 2, 3);
    InsertNode(M, 1, 4, 5);
    InsertNode(M, 2, 1, 7);
    InsertNode(M, 3, 3, 9);
}

int main(void)
{
    CrossList M;
    int ret;

    printf("请输入稀疏矩阵的行数、列数、非零元素个数，再输入各三元组：\n");
    printf("（例如：3 4 4 然后依次输入 1 2 3 / 1 4 5 / 2 1 7 / 3 3 9）\n");
    ret = CreateCrossList(&M);
    if (ret == 0) {
        printf("未读到输入，使用示例数据演示。\n\n");
        SetDemo(&M);
    } else if (ret < 0) {
        return 1;
    }

    PrintByRow("十字链表（按行遍历）", &M);
    PrintByColumn("十字链表（按列遍历）", &M);
    PrintMatrix("对应的矩阵", &M);

    DestroyCrossList(&M);
    return 0;
}
