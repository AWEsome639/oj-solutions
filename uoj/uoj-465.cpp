// UOJ #465 【HNOI2019】校园旅行
// 模型：f[u][v] = 存在 u->v 的回文标号游走。
// 基态 f[u][u]=true；同色边 (u,v) 有 f[u][v]=true。
// 转移 f[u][v] & (u,u'),(v,v') & c[u']=c[v'] => f[u'][v']。
// 缩边：同色块二分图留生成树，非二分图留生成树+一条奇环边；
//       异色边块（必按颜色交替）留生成树。缩后边数 <= 3n，BFS 闭包 O(n^2)。
// 标准 IO，只读 stdin；越界一律 abort()。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXBUF = 1 << 24;
static char ibuf[MAXBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, MAXBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int ch = gc();
    while (ch != -1 && (ch < '0' || ch > '9')) ch = gc();
    if (ch == -1) abort();               // 输入越界：abort
    int x = 0;
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - '0');
        if (x > 1000000000) abort();     // 数值越界：abort
        ch = gc();
    }
    return x;
}

int main() {
    int n = readInt();
    int m = readInt();
    int q = readInt();
    if (n < 1 || n > 5000) abort();
    if (m < 0 || m > 500000) abort();
    if (q < 1 || q > 100000) abort();

    static char lab[5005];
    {
        int ch = gc();
        while (ch != -1 && ch != '0' && ch != '1') ch = gc();
        if (ch == -1) abort();
        for (int i = 0; i < n; i++) {
            lab[i] = (char)ch;
            ch = gc();
        }
        if (lab[0] != '0' && lab[0] != '1') abort();
    }

    vector<int> eu(m), ev(m);
    vector<vector<int> > sameAdj[2];
    for (int c = 0; c < 2; c++) sameAdj[c].resize(n);
    vector<vector<int> > crossAdj;
    crossAdj.resize(n);
    for (int i = 0; i < m; i++) {
        int u = readInt() - 1;
        int v = readInt() - 1;
        if (u < 0 || u >= n || v < 0 || v >= n) abort();
        eu[i] = u; ev[i] = v;
        int cu = lab[u] - '0', cv = lab[v] - '0';
        if (cu == cv) {
            sameAdj[cu][u].push_back(v);
            sameAdj[cu][v].push_back(u);
        } else {
            crossAdj[u].push_back(v);
            crossAdj[v].push_back(u);
        }
    }

    // 缩后邻接：radj[u][c] = u 的缩图邻居中颜色为 c 的
    vector<vector<int> > radj[2];
    for (int c = 0; c < 2; c++) radj[c].resize(n);
    vector<unsigned char> vis(n, 0);
    static int par[5005];
    static unsigned char par2[5005];

    // 同色块：生成树；非二分图补一条奇环边
    for (int c = 0; c < 2; c++) {
        for (int s = 0; s < n; s++) {
            if (vis[s] || (lab[s] - '0') != c) continue;
            static int st[5005];
            int top = 0;
            st[top++] = s;
            vis[s] = 1;
            par[s] = -1;
            par2[s] = 0;
            int oddU = -1, oddV = -1;
            while (top) {
                int u = st[--top];
                for (size_t k = 0; k < sameAdj[c][u].size(); k++) {
                    int w = sameAdj[c][u][k];
                    if (!vis[w]) {
                        vis[w] = 1;
                        par[w] = u;
                        par2[w] = par2[u] ^ 1;
                        radj[c][u].push_back(w);
                        radj[c][w].push_back(u);
                        st[top++] = w;
                    } else if (par2[w] == par2[u]) {
                        oddU = u; oddV = w;   // 奇环边（记录一条即可）
                    }
                }
            }
            if (oddU >= 0) {
                radj[c][oddU].push_back(oddV);
                radj[c][oddV].push_back(oddU);
            }
        }
    }

    // 异色块：生成树（独立 visited）
    vector<unsigned char> visC(n, 0);
    for (int s = 0; s < n; s++) {
        if (visC[s]) continue;
        static int st[5005];
        int top = 0;
        st[top++] = s;
        visC[s] = 1;
        while (top) {
            int u = st[--top];
            for (size_t k = 0; k < crossAdj[u].size(); k++) {
                int w = crossAdj[u][k];
                if (!visC[w]) {
                    visC[w] = 1;
                    int cw = lab[w] - '0';
                    radj[cw][u].push_back(w);
                    radj[lab[u] - '0'][w].push_back(u);
                    st[top++] = w;
                }
            }
        }
    }

    // BFS 闭包
    const int W = (n + 63) >> 6;
    vector<uint64_t> bits((size_t)n * (size_t)W, 0);
    vector<int> que;
    que.reserve(1 << 20);

    for (int v = 0; v < n; v++) {
        size_t off = (size_t)v * W + (v >> 6);
        if (!((bits[off] >> (v & 63)) & 1ULL)) {
            bits[off] |= 1ULL << (v & 63);
            que.push_back(v * n + v);
        }
    }
    for (int i = 0; i < m; i++) {
        int u = eu[i], v = ev[i];
        if (lab[u] != lab[v]) continue;
        size_t o1 = (size_t)u * W + (v >> 6);
        size_t o2 = (size_t)v * W + (u >> 6);
        if (!((bits[o1] >> (v & 63)) & 1ULL)) {
            bits[o1] |= 1ULL << (v & 63);
            bits[o2] |= 1ULL << (u & 63);
            que.push_back(u * n + v);
        }
    }

    size_t head = 0;
    while (head < que.size()) {
        int cur = que[head++];
        int u = cur / n, v = cur - u * n;
        for (int t = 0; t < 2; t++) {
            const vector<int> &au = radj[t][u];
            const vector<int> &av = radj[t][v];
            if (au.empty() || av.empty()) continue;
            for (size_t i = 0; i < au.size(); i++) {
                int x = au[i];
                uint64_t *rowx = &bits[(size_t)x * W];
                for (size_t j = 0; j < av.size(); j++) {
                    int y = av[j];
                    if (!((rowx[y >> 6] >> (y & 63)) & 1ULL)) {
                        rowx[y >> 6] |= 1ULL << (y & 63);
                        bits[(size_t)y * W + (x >> 6)] |= 1ULL << (x & 63);
                        que.push_back(x * n + y);
                    }
                }
            }
        }
    }

    // 输出
    {
        static char obuf[1 << 22];
        int opos = 0;
        for (int i = 0; i < q; i++) {
            int x = readInt() - 1;
            int y = readInt() - 1;
            if (x < 0 || x >= n || y < 0 || y >= n) abort();
            bool ok = ((bits[(size_t)x * W + (y >> 6)] >> (y & 63)) & 1ULL) != 0;
            if (ok) {
                obuf[opos++] = 'Y'; obuf[opos++] = 'E'; obuf[opos++] = 'S';
            } else {
                obuf[opos++] = 'N'; obuf[opos++] = 'O';
            }
            obuf[opos++] = '\n';
            if (opos > (1 << 22) - 16) {
                fwrite(obuf, 1, opos, stdout);
                opos = 0;
            }
        }
        if (opos) fwrite(obuf, 1, opos, stdout);
    }
    return 0;
}
