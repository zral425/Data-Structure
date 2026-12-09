#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 8              
#define M (2 * N - 1)   

typedef struct {
    char   ch;          /* '*' for internal nodes */
    double weight;
    int    parent, lchild, rchild;
} HTNode;

typedef HTNode  *HuffmanTree;   /* HT[0] unused */
typedef char   **HuffmanCode;   /* HC[0] unused */

/* pick the two smallest weights with parent == 0 in HT[1..upto] */
static void select_two_min(HuffmanTree HT, int upto, int *s1, int *s2)
{
    int i;
    *s1 = *s2 = 0;
    for (i = 1; i <= upto; ++i) {
        if (HT[i].parent != 0) continue;
        if (*s1 == 0 || HT[i].weight < HT[*s1].weight) {
            *s2 = *s1;
            *s1 = i;
        } else if (*s2 == 0 || HT[i].weight < HT[*s2].weight) {
            *s2 = i;
        }
    }
}

/* (1) construct the tree; print each merge step */
static void build_huffman_tree(HuffmanTree HT)
{
    int i, s1, s2;
    printf("=== (1) merge steps ===\n");
    for (i = N + 1; i <= M; ++i) {
        select_two_min(HT, i - 1, &s1, &s2);
        HT[s1].parent = HT[s2].parent = i;
        HT[i].lchild  = s1;   /* smaller weight -> left  -> 0 */
        HT[i].rchild  = s2;   /* larger  weight -> right -> 1 */
        HT[i].weight  = HT[s1].weight + HT[s2].weight;
        HT[i].ch      = '*';
        printf("  %2d. HT[%2d](%4.2f) + HT[%2d](%4.2f) = %4.2f  -> HT[%2d]\n",
               i - N, s1, HT[s1].weight, s2, HT[s2].weight, HT[i].weight, i);
    }
}

static void print_ht_table(HuffmanTree HT)
{
    int i;
    printf("\n=== Huffman tree storage (HT[0] unused) ===\n");
    printf("  idx  ch  weight  parent  lchild  rchild\n");
    for (i = 1; i <= M; ++i)
        printf("  %3d   %c   %5.2f    %4d    %4d    %4d\n",
               i, HT[i].ch, HT[i].weight,
               HT[i].parent, HT[i].lchild, HT[i].rchild);
}

/* (2) left=0 right=1, (3) root-to-leaf path is the code */
static void print_tree(HuffmanTree HT, int root, int depth, const char *edge)
{
    int k;
    for (k = 0; k < depth; ++k) printf("      ");
    if (edge[0]) printf("%s--", edge);
    if (root <= N)
        printf("%c (%.2f) HT[%d]\n", HT[root].ch, HT[root].weight, root);
    else
        printf("* (%.2f) HT[%d]\n", HT[root].weight, root);
    if (HT[root].lchild) print_tree(HT, HT[root].lchild, depth + 1, "0");
    if (HT[root].rchild) print_tree(HT, HT[root].rchild, depth + 1, "1");
}

static void build_codes(HuffmanTree HT, HuffmanCode HC)
{
    int i, start, c, p;
    char *cd = (char *)malloc((N + 1) * sizeof(char));
    cd[N] = '\0';
    for (i = 1; i <= N; ++i) {
        start = N;
        c = i;
        p = HT[i].parent;
        while (p != 0) {                       /* walk up, then reverse */
            cd[--start] = (HT[p].lchild == c) ? '0' : '1';
            c = p;
            p = HT[p].parent;
        }
        HC[i] = (char *)malloc((N - start + 1) * sizeof(char));
        strcpy(HC[i], &cd[start]);
    }
    free(cd);
}

/* fixed-length code: ceil(log2 N) bits, binary of (i-1) */
static int fixed_bits(void)
{
    int bits = 0, x = 1;
    while (x < N) { x <<= 1; ++bits; }
    return bits;
}

static void fixed_code(int i, int bits, char out[])
{
    int k;
    for (k = 0; k < bits; ++k)
        out[k] = ((i - 1) >> (bits - 1 - k)) & 1 ? '1' : '0';
    out[bits] = '\0';
}

static int is_prefix_free(HuffmanCode HC)
{
    int i, j;
    for (i = 1; i <= N; ++i)
        for (j = 1; j <= N; ++j)
            if (i != j && strncmp(HC[i], HC[j], strlen(HC[i])) == 0)
                return 0;
    return 1;
}

int main(void)
{
    const char  sym[N + 1] = { '\0', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h' };
    const double w[N + 1]  = { 0.0, 0.30, 0.07, 0.10, 0.03, 0.20, 0.06, 0.22, 0.02 };
    HuffmanTree HT = (HuffmanTree)malloc((M + 1) * sizeof(HTNode));
    HuffmanCode HC = (HuffmanCode)malloc((N + 1) * sizeof(char *));
    int i, k, bits;
    double wpl = 0.0, avg, flen;
    char fixed[N + 1];
    char bitstream[256] = "", decoded[N + 1];
    int node, dn = 0;

    for (i = 0; i <= M; ++i) {
        HT[i].ch     = (i >= 1 && i <= N) ? sym[i] : '*';
        HT[i].weight = (i >= 1 && i <= N) ? w[i]   : 0.0;
        HT[i].parent = HT[i].lchild = HT[i].rchild = 0;
        if (i <= N) HC[i] = NULL;
    }

    build_huffman_tree(HT);
    print_ht_table(HT);

    printf("\n=== (2)(3) tree: left edge 0, right edge 1 ===\n");
    print_tree(HT, M, 0, "");

    build_codes(HT, HC);
    bits = fixed_bits();

    printf("\n=== (3)(4) code table ===\n");
    printf("  char  freq   Huffman   len   fixed   freq*len\n");
    for (i = 1; i <= N; ++i) {
        fixed_code(i, bits, fixed);
        printf("   %c    %4.2f  %-8s  %3d   %-5s   %6.2f\n",
               HT[i].ch, HT[i].weight, HC[i],
               (int)strlen(HC[i]), fixed, HT[i].weight * strlen(HC[i]));
        wpl += HT[i].weight * strlen(HC[i]);
    }
    avg  = wpl;                 /* weights sum to 1.0 */
    flen = (double)bits;

    printf("\n=== (4) compression ===\n");
    printf("  fixed-length code : %d bits/symbol (a=000 ... h=111)\n", bits);
    printf("  WPL / avg Huffman : %.2f bits/symbol\n", avg);
    printf("  compressed/orig   : %.4f  (%.2f%%)\n", avg / flen, 100.0 * avg / flen);
    printf("  orig/compressed   : %.4f : 1\n", flen / avg);
    printf("  space saving      : %.2f%%\n", 100.0 * (1.0 - avg / flen));
    printf("  expected per 100 symbols : %.0f bits (Huffman) vs %d bits (fixed)\n",
           100.0 * avg, 100 * bits);
    printf("  prefix-free check : %s\n", is_prefix_free(HC) ? "OK" : "FAIL");

    /* encode/decode self-check on "abcdefgh" */
    for (i = 1; i <= N; ++i) strcat(bitstream, HC[i]);
    node = M;
    for (k = 0; bitstream[k]; ++k) {
        node = (bitstream[k] == '0') ? HT[node].lchild : HT[node].rchild;
        if (HT[node].lchild == 0 && HT[node].rchild == 0) {
            decoded[dn++] = HT[node].ch;
            node = M;
        }
    }
    decoded[dn] = '\0';
    printf("  bitstream(\"abcdefgh\") = %s (%d bits, fixed = %d bits) [uniform sample, not weighted]\n",
           bitstream, (int)strlen(bitstream), bits * N);
    printf("  decode check : %s -> %s\n", decoded,
           strcmp(decoded, "abcdefgh") == 0 ? "OK" : "FAIL");

    for (i = 1; i <= N; ++i) free(HC[i]);
    free(HC);
    free(HT);
    return 0;
}