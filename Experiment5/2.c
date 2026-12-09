#include <stdio.h>

#define MAXSIZE 1000  
#define MAXRC   100    

typedef int ElemType;


typedef struct {
    int i, j;
    ElemType e;
} Triple;

typedef struct {
    Triple data[MAXSIZE];
    int mu, nu, tu;   
} TSMatrix;

void ComputeRPos(TSMatrix A, int rpos[])
{
    int row, k;

    for (row = 0; row <= A.mu; row++)
        rpos[row] = 0;
    for (k = 0; k < A.tu; k++)
        rpos[A.data[k].i + 1]++;         
    for (row = 1; row <= A.mu; row++)
        rpos[row] += rpos[row - 1];    
}

int MultiplyTSMatrix(TSMatrix M, TSMatrix N, TSMatrix *Q)
{
    int rposM[MAXRC + 1], rposN[MAXRC + 1];
    int ctemp[MAXRC];    
    int arow, p, q, brow, ccol;

    if (M.nu != N.mu)
        return 0;

    Q->mu = M.mu;
    Q->nu = N.nu;
    Q->tu = 0;
    if (M.tu == 0 || N.tu == 0)
        return 1;

    ComputeRPos(M, rposM);
    ComputeRPos(N, rposN);

    for (arow = 0; arow < M.mu; arow++) {
        for (ccol = 0; ccol < N.nu; ccol++)
            ctemp[ccol] = 0;

        for (p = rposM[arow]; p < rposM[arow + 1]; p++) {
            brow = M.data[p].j;

            for (q = rposN[brow]; q < rposN[brow + 1]; q++) {
                ccol = N.data[q].j;
                ctemp[ccol] += M.data[p].e * N.data[q].e;
            }
        }
        for (ccol = 0; ccol < N.nu; ccol++) {
            if (ctemp[ccol] != 0) {
                if (Q->tu >= MAXSIZE)
                    return -1;
                Q->data[Q->tu].i = arow;
                Q->data[Q->tu].j = ccol;
                Q->data[Q->tu].e = ctemp[ccol];
                Q->tu++;
            }
        }
    }
    return 1;
}

void PrintTriples(const char *title, TSMatrix A)
{
    int k;

    printf("%s：%d 行 %d 列，共 %d 个非零元素\n", title, A.mu, A.nu, A.tu);
    printf("%6s%6s%8s\n", "行", "列", "值");
    for (k = 0; k < A.tu; k++)
        printf("%6d%6d%8d\n", A.data[k].i + 1, A.data[k].j + 1, A.data[k].e);
    printf("\n");
}

void PrintMatrix(const char *title, TSMatrix A)
{
    static int a[MAXRC][MAXRC];
    int r, c, k;

    for (r = 0; r < A.mu; r++)
        for (c = 0; c < A.nu; c++)
            a[r][c] = 0;
    for (k = 0; k < A.tu; k++)
        a[A.data[k].i][A.data[k].j] = A.data[k].e;

    printf("%s：\n", title);
    for (r = 0; r < A.mu; r++) {
        for (c = 0; c < A.nu; c++)
            printf("%6d", a[r][c]);
        printf("\n");
    }
    printf("\n");
}

int ReadMatrix(TSMatrix *A)
{
    int k;

    if (scanf("%d%d%d", &A->mu, &A->nu, &A->tu) != 3)
        return 0;
    if (A->mu < 0 || A->nu < 0 || A->mu > MAXRC || A->nu > MAXRC ||
        A->tu < 0 || A->tu > MAXSIZE) {
        fprintf(stderr, "错误：矩阵规模超出了允许范围。\n");
        return -1;
    }

    for (k = 0; k < A->tu; k++) {
        if (scanf("%d%d%d", &A->data[k].i, &A->data[k].j, &A->data[k].e) != 3) {
            fprintf(stderr, "错误：三元组数据不完整。\n");
            return -1;
        }
        if (A->data[k].i < 1 || A->data[k].i > A->mu ||
            A->data[k].j < 1 || A->data[k].j > A->nu) {
            fprintf(stderr, "错误：第 %d 个三元组的下标越界。\n", k + 1);
            return -1;
        }
        if (k > 0 &&
            (A->data[k].i < A->data[k - 1].i ||
             (A->data[k].i == A->data[k - 1].i &&
              A->data[k].j < A->data[k - 1].j))) {
            fprintf(stderr, "错误：三元组必须按行优先顺序输入。\n");
            return -1;
        }
        A->data[k].i--; 
        A->data[k].j--;
    }
    return 1;
}

void SetDemo(TSMatrix *M, TSMatrix *N)
{
    M->mu = 3; M->nu = 3; M->tu = 5;
    M->data[0].i = 0; M->data[0].j = 0; M->data[0].e = 1;
    M->data[1].i = 0; M->data[1].j = 2; M->data[1].e = 2;
    M->data[2].i = 1; M->data[2].j = 1; M->data[2].e = 3;
    M->data[3].i = 2; M->data[3].j = 0; M->data[3].e = 4;
    M->data[4].i = 2; M->data[4].j = 2; M->data[4].e = 5;

    N->mu = 3; N->nu = 3; N->tu = 3;
    N->data[0].i = 0; N->data[0].j = 1; N->data[0].e = 1;
    N->data[1].i = 1; N->data[1].j = 0; N->data[1].e = 2;
    N->data[2].i = 2; N->data[2].j = 2; N->data[2].e = 3;
}

int main(void)
{
    TSMatrix M, N, Q;
    int ret;

    printf("请输入矩阵 M 的行数、列数、非零元素个数，再输入各三元组：\n");
    ret = ReadMatrix(&M);
    if (ret == 0) {
        printf("未读到输入，使用示例数据演示。\n\n");
        SetDemo(&M, &N);
    } else if (ret < 0) {
        return 1;
    } else {
        printf("请输入矩阵 N 的行数、列数、非零元素个数，再输入各三元组：\n");
        ret = ReadMatrix(&N);
        if (ret <= 0) {
            if (ret == 0)
                fprintf(stderr, "错误：缺少矩阵 N 的数据。\n");
            return 1;
        }
    }

    PrintTriples("矩阵 M 的三元组表", M);
    PrintMatrix("矩阵 M", M);
    PrintTriples("矩阵 N 的三元组表", N);
    PrintMatrix("矩阵 N", N);

    ret = MultiplyTSMatrix(M, N, &Q);
    if (ret == 0) {
        fprintf(stderr, "错误：M 的列数（%d）与 N 的行数（%d）不相等，无法相乘。\n",
                M.nu, N.mu);
        return 1;
    }
    if (ret < 0) {
        fprintf(stderr, "错误：乘积的非零元素个数超过了 MAXSIZE。\n");
        return 1;
    }

    PrintTriples("乘积矩阵 Q = M × N 的三元组表", Q);
    PrintMatrix("乘积矩阵 Q = M × N", Q);

    return 0;
}