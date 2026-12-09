#include <stdio.h>
#define MAXSIZE 1000  
#define MAXRC 100

typedef int ElemType;

typedef struct {
    int i, j;
    ElemType e;
} Triple;
typedef struct {
    Triple data[MAXSIZE];
    int mu, nu, tu;   
} TSMatrix;

void FastTransposeTSMatrix(TSMatrix M, TSMatrix *T)
{
    int num[MAXRC];    
    int cpot[MAXRC];  
    int col, p, q;

    T->mu = M.nu;
    T->nu = M.mu;
    T->tu = M.tu;
    if (M.tu == 0)
        return;

    for (col = 0; col < M.nu; col++)
        num[col] = 0;
    for (p = 0; p < M.tu; p++)
        num[M.data[p].j]++;

    cpot[0] = 0;
    for (col = 1; col < M.nu; col++)
        cpot[col] = cpot[col - 1] + num[col - 1];

    for (p = 0; p < M.tu; p++) {
        col = M.data[p].j;
        q = cpot[col]++;             
        T->data[q].i = M.data[p].j;  
        T->data[q].j = M.data[p].i;
        T->data[q].e = M.data[p].e;
    }
}

void PrintTriples(const char *title, TSMatrix M)
{
    int k;

    printf("%s：%d 行 %d 列，共 %d 个非零元素\n", title, M.mu, M.nu, M.tu);
    printf("%6s%6s%8s\n", "行", "列", "值");
    for (k = 0; k < M.tu; k++)
        printf("%6d%6d%8d\n", M.data[k].i + 1, M.data[k].j + 1, M.data[k].e);
    printf("\n");
}

void PrintMatrix(const char *title, TSMatrix M)
{
    static int a[MAXRC][MAXRC];
    int r, c, k;

    for (r = 0; r < M.mu; r++)
        for (c = 0; c < M.nu; c++)
            a[r][c] = 0;
    for (k = 0; k < M.tu; k++)
        a[M.data[k].i][M.data[k].j] = M.data[k].e;

    printf("%s：\n", title);
    for (r = 0; r < M.mu; r++) {
        for (c = 0; c < M.nu; c++)
            printf("%6d", a[r][c]);
        printf("\n");
    }
    printf("\n");
}

int ReadMatrix(TSMatrix *M)
{
    int k;

    if (scanf("%d%d%d", &M->mu, &M->nu, &M->tu) != 3)
        return 0;
    if (M->mu < 0 || M->nu < 0 || M->mu > MAXRC || M->nu > MAXRC ||
        M->tu < 0 || M->tu > MAXSIZE) {
        fprintf(stderr, "错误：矩阵规模超出了允许范围。\n");
        return -1;
    }

    for (k = 0; k < M->tu; k++) {
        if (scanf("%d%d%d", &M->data[k].i, &M->data[k].j, &M->data[k].e) != 3) {
            fprintf(stderr, "错误：三元组数据不完整。\n");
            return -1;
        }
        if (M->data[k].i < 1 || M->data[k].i > M->mu ||
            M->data[k].j < 1 || M->data[k].j > M->nu) {
            fprintf(stderr, "错误：第 %d 个三元组的下标越界。\n", k + 1);
            return -1;
        }
        if (k > 0 &&
            (M->data[k].i < M->data[k - 1].i ||
             (M->data[k].i == M->data[k - 1].i &&
              M->data[k].j < M->data[k - 1].j))) {
            fprintf(stderr, "错误：三元组必须按行优先顺序输入。\n");
            return -1;
        }
        M->data[k].i--;  
        M->data[k].j--;
    }
    return 1;
}

int main(void)
{
    TSMatrix M, T;
    int ret;

    printf("请输入稀疏矩阵的行数、列数、非零元素个数，再输入各三元组：\n");
    printf("（例如：3 5 4 然后依次输入 1 2 5 / 1 5 3 / 2 1 1 / 3 3 4）\n");
    ret = ReadMatrix(&M);

    if (ret == 0) {
        printf("未读到输入，使用示例数据演示。\n\n");
        M.mu = 3;
        M.nu = 5;
        M.tu = 4;
        M.data[0].i = 0; M.data[0].j = 1; M.data[0].e = 5;
        M.data[1].i = 0; M.data[1].j = 4; M.data[1].e = 3;
        M.data[2].i = 1; M.data[2].j = 0; M.data[2].e = 1;
        M.data[3].i = 2; M.data[3].j = 2; M.data[3].e = 4;
    } else if (ret < 0) {
        return 1;
    }

    PrintTriples("转置前的三元组表", M);
    PrintMatrix("转置前的矩阵", M);

    FastTransposeTSMatrix(M, &T);

    PrintTriples("转置后的三元组表", T);
    PrintMatrix("转置后的矩阵", T);

    return 0;
}
