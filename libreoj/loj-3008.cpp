#include <cstdio>
#include <vector>
using namespace std;

typedef unsigned long long ull;

static int n;
static vector<int> lc, rc, val, sz;
static vector<ull> hf1, hb1, hf2, hb2;

/* EOF 必须处理：原码在 freopen 失败时 getchar() 永远返回 EOF，
   而 while 里既不等于 '-' 也不是数字 ⇒ 死循环，本地跑样例直接挂住。
   实测：不加这行 return，喂 stdin 会超时 180s 无输出。 */
static int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int s = 1;
    if (c == '-') { s = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * s;
}

int main() {
    /* 原题是文件 IO（tree.in / tree.out），但 LOJ 上有的点用标准输入输出。
       只在文件真的存在时才重定向，否则保持 stdin/stdout。 */
    /* 只按「tree.in 是否存在」判断是不是文件 IO 模式。
       ⛔ 不能拿 fopen("tree.out","w") 来判断 —— 它会**建出**那个文件，永远为真，
       结果输出全写进 tree.out、stdout 空，本地样例比对必然失败（实测）。 */
    FILE *fin = fopen("tree.in", "r");
    if (fin) {
        fclose(fin);
        freopen("tree.in", "r", stdin);
        freopen("tree.out", "w", stdout);
    }
    n = readInt();
    val.assign(n + 1, 0);
    lc.assign(n + 1, 0);
    rc.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) val[i] = readInt();
    for (int i = 1; i <= n; ++i) {
        lc[i] = readInt();
        rc[i] = readInt();
        if (lc[i] < 0) lc[i] = 0;
        if (rc[i] < 0) rc[i] = 0;
    }
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        if (lc[u]) st.push_back(lc[u]);
        if (rc[u]) st.push_back(rc[u]);
    }
    sz.assign(n + 1, 0);
    hf1.assign(n + 1, 0); hb1.assign(n + 1, 0);
    hf2.assign(n + 1, 0); hb2.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int l = lc[u], r = rc[u];
        sz[u] = 1 + sz[l] + sz[r];
        hf1[u] = (ull)val[u] * 1000003ULL + hf1[l] * 1000033ULL + hf1[r] * 1000037ULL + (ull)sz[u] * 1000039ULL;
        hb1[u] = (ull)val[u] * 1000003ULL + hb1[r] * 1000033ULL + hb1[l] * 1000037ULL + (ull)sz[u] * 1000039ULL;
        hf2[u] = (ull)val[u] * 1000081ULL + hf2[l] * 1000099ULL + hf2[r] * 1000117ULL + (ull)sz[u] * 1000121ULL;
        hb2[u] = (ull)val[u] * 1000081ULL + hb2[r] * 1000099ULL + hb2[l] * 1000117ULL + (ull)sz[u] * 1000121ULL;
    }
    int ans = 0;
    for (int u = 1; u <= n; ++u) {
        int l = lc[u], r = rc[u];
        if (sz[l] != sz[r]) continue;
        if (hf1[l] == hb1[r] && hf1[r] == hb1[l] && hf2[l] == hb2[r] && hf2[r] == hb2[l]) {
            if (sz[u] > ans) ans = sz[u];
        }
    }
    printf("%d\n", ans);
    return 0;
}
