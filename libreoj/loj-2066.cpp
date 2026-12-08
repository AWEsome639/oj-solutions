// LOJ 2066 「SDOI2016」墙上的句子
// 关键：题面保证每一行的单词「全部 >= 反转」或「全部 <= 反转」。反转阅读方向后
// 逐词符号整体翻转，所以该性质对方向不变 —— 于是每一行的单词符号类型（<型/ >型）
// 是固定的。给每行定义 type(type=1 表示该行非回文单词都满足 s > rev(s))，令
// y_line = 阅读方向(1=正序) xor type，则一个「词类」（s 与 rev(s) 合并）内部的所有
// 单词贡献相同 当且仅当 这些行的 y 全部相同。因此：答案 = 回文单词种类数 +
// 2 * (被割开的词类数)，用「超边最小割」建图（Lawler 展开）求最小割即可。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct Dinic {
    struct E { int to, cap, rev; };
    vector<vector<E>> g;
    vector<int> level, iter;
    void init(int n) { g.assign(n, vector<E>()); }
    void add(int u, int v, int cap) {
        g[u].push_back(E{v, cap, (int)g[v].size()});
        g[v].push_back(E{u, 0, (int)g[u].size() - 1});
    }
    bool bfs(int s, int t) {
        level.assign(g.size(), -1);
        vector<int> q; q.reserve(g.size());
        level[s] = 0; q.push_back(s);
        for (size_t h = 0; h < q.size(); ++h) {
            int u = q[h];
            for (size_t i = 0; i < g[u].size(); ++i) {
                E &e = g[u][i];
                if (e.cap > 0 && level[e.to] < 0) { level[e.to] = level[u] + 1; q.push_back(e.to); }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = iter[u]; i < (int)g[u].size(); ++i) {
            E &e = g[u][i];
            if (e.cap > 0 && level[u] + 1 == level[e.to]) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            iter.assign(g.size(), 0);
            int f;
            while ((f = dfs(s, t, 1 << 29)) > 0) flow += f;
        }
        return flow;
    }
};

static const int INF = 10000000;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> rd(n), cd(m);
        for (int i = 0; i < n; ++i) scanf("%d", &rd[i]);
        for (int j = 0; j < m; ++j) scanf("%d", &cd[j]);
        vector<string> g(n);
        char buf[128];
        for (int i = 0; i < n; ++i) { scanf("%s", buf); g[i] = buf; }

        // lineType: -1 未知, 0 = 该行非回文单词满足 s<rev(s), 1 = s>rev(s)
        vector<int> lineType(n + m, -1);
        unordered_set<string> pals;
        unordered_map<string, int> classId;
        vector<vector<int>> classLines;  // 每个词类包含的行集合(去重后)

        // 处理一个 run 的字符串 s，所属行 l
        auto handle = [&](const string &s, int l) {
            int L = (int)s.size();
            bool pal = true;
            for (int a = 0, b = L - 1; a < b; ++a, --b)
                if (s[a] != s[b]) { pal = false; break; }
            if (pal) { pals.insert(s); return; }
            string rs(s.rbegin(), s.rend());
            int type = (s > rs) ? 1 : 0;
            if (lineType[l] < 0) lineType[l] = type;
            const string &key = (s < rs) ? s : rs;
            unordered_map<string, int>::iterator it = classId.find(key);
            int cid;
            if (it == classId.end()) { cid = (int)classLines.size(); classId[key] = cid; classLines.push_back(vector<int>()); }
            else cid = it->second;
            if (classLines[cid].empty() || classLines[cid].back() != l) classLines[cid].push_back(l);
        };

        // 横向 run
        for (int i = 0; i < n; ++i) {
            int j = 0;
            while (j < m) {
                if (g[i][j] == '_') { ++j; continue; }
                int k = j;
                while (k < m && g[i][k] != '_') ++k;
                handle(g[i].substr(j, k - j), i);
                j = k;
            }
        }
        // 纵向 run
        for (int j = 0; j < m; ++j) {
            int i = 0;
            while (i < n) {
                if (g[i][j] == '_') { ++i; continue; }
                int k = i;
                string s;
                while (k < n && g[k][j] != '_') { s.push_back(g[k][j]); ++k; }
                handle(s, n + j);
                i = k;
            }
        }

        // 建图
        int base = 2;                    // 0 = S, 1 = T
        int lineNode = base;             // n+m 个
        int clsNode = lineNode + n + m;  // 每类 2 个
        Dinic din;
        int need = clsNode;
        for (size_t c = 0; c < classLines.size(); ++c)
            if (classLines[c].size() >= 2) need += 2;
        din.init(need);
        // 固定方向的行 -> y = x xor type
        for (int i = 0; i < n; ++i) {
            if (rd[i] != 0 && lineType[i] >= 0) {
                int y = ((rd[i] == 1) ? 1 : 0) ^ lineType[i];
                if (y == 0) din.add(0, lineNode + i, INF);
                else din.add(lineNode + i, 1, INF);
            }
        }
        for (int j = 0; j < m; ++j) {
            if (cd[j] != 0 && lineType[n + j] >= 0) {
                int y = ((cd[j] == 1) ? 1 : 0) ^ lineType[n + j];
                if (y == 0) din.add(0, lineNode + n + j, INF);
                else din.add(lineNode + n + j, 1, INF);
            }
        }
        int ptr = clsNode;
        for (size_t c = 0; c < classLines.size(); ++c) {
            if (classLines[c].size() < 2) continue;
            int ein = ptr++, eout = ptr++;
            din.add(ein, eout, 2);
            for (size_t t = 0; t < classLines[c].size(); ++t) {
                int ln = lineNode + classLines[c][t];
                din.add(eout, ln, INF);
                din.add(ln, ein, INF);
            }
        }
        long long flow = din.maxflow(0, 1);
        long long ans = (long long)pals.size() + flow;
        printf("%lld\n", ans);
    }
    return 0;
}
