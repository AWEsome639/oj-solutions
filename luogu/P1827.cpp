// P1827 美国血统：由「中序 + 前序」重建，输出后序
// 前序首字符 = 根；在中序里找到它，左边是左子树、右边是右子树
#include <cstdio>
#include <cstring>
static char in[64], pre[64];
static int n;
static void dfs(int il, int ir, int pl, int pr) {
    if (il > ir) return;
    char root = pre[pl];
    int k = il;
    while (in[k] != root) ++k;
    int llen = k - il;
    dfs(il, k - 1, pl + 1, pl + llen);        // 左子树
    dfs(k + 1, ir, pl + llen + 1, pr);        // 右子树
    putchar(root);                             // 根最后输出
}
int main() {
    if (scanf("%s", in) != 1) return 0;
    if (scanf("%s", pre) != 1) return 0;
    n = (int)strlen(in);
    dfs(0, n - 1, 0, n - 1);
    putchar('\n');
    return 0;
}
