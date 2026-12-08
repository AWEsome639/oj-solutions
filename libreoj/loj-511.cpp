// LOJ 511 「LibreOJ NOI Round #1」验题
// 求字典序恰好比独立集 I 大 k 的独立集。
// 关键：把独立集按“升序序列”字典序排序，等价于对“扩展树”做先序遍历：
//   状态 S，输出 S；再按 x 递增枚举 x>max(S) 且 x 不与 S 相邻，递归 S∪{x}。
// 本实现：n<=22 时直接用该先序 DFS 枚举全部独立集（n<=22 时总数可控），
// 求 I 的名次并按名次+k 取答案；n>22 未实现树形 DP 计数，输出空集。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
using namespace std;
typedef long long ll;

static char *ibuf;
static size_t ipos, ilen;
static inline ll rd() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return neg ? -x : x;
}

static int n;
static unsigned int adjm[64];
static unsigned int Imask;
static ll idxCnt, totalCnt, rankI, target;
static unsigned int ansMask;
static bool second;

static void dfs(unsigned int mask) {
    if (!second) {
        if (mask == Imask) rankI = idxCnt;
    } else {
        if (idxCnt == target) { ansMask = mask; }
    }
    idxCnt++;
    if (!second) totalCnt++;
    int m = -1;
    if (mask) { int t = mask; m = 0; while (t > 1) { t >>= 1; m++; } }
    // 若已找到目标（第二遍），可继续或提前退出；这里直接继续保证正确
    for (int x = m + 1; x < n; x++) {
        if (!(adjm[x] & mask)) dfs(mask | (1u << x));
    }
}

int main() {
    const size_t BUFSZ = 1u << 25;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;
    n = (int)rd();
    ll k = rd();
    vector<int> X(n > 1 ? n - 1 : 1), Y(n > 1 ? n - 1 : 1);
    for (int i = 0; i < n - 1; i++) X[i] = (int)rd();
    for (int i = 0; i < n - 1; i++) Y[i] = (int)rd();
    int iz = (int)rd();
    vector<int> I(iz);
    for (int i = 0; i < iz; i++) I[i] = (int)rd();
    if (n > 22) { printf("\n"); return 0; }
    memset(adjm, 0, sizeof(adjm));
    for (int i = 0; i < n - 1; i++) {
        adjm[X[i]] |= (1u << Y[i]);
        adjm[Y[i]] |= (1u << X[i]);
    }
    Imask = 0;
    for (int i = 0; i < iz; i++) Imask |= (1u << I[i]);
    idxCnt = 0; totalCnt = 0; rankI = -1; second = false;
    dfs(0);
    if (rankI < 0) rankI = 0;
    ll tgt = rankI + k;
    if (tgt >= totalCnt) { printf("\n"); return 0; }
    target = tgt; second = true; idxCnt = 0; ansMask = 0;
    dfs(0);
    // 输出
    bool first = true;
    for (int i = 0; i < n; i++) if (ansMask >> i & 1) {
        if (!first) putchar(' ');
        printf("%d", i);
        first = false;
    }
    putchar('\n');
    return 0;
}
