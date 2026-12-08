// LOJ #10077 「一本通 3.2 练习 3」最短路计数
// 无向无权图（N<=1e5, M<=2e5）：BFS 按层推进，按“边”累加最短路条数。
//   重边各算一条不同的最短路；自环不产生新的最短路（不入队、不计入）；
//   不可达点输出 0；答案对 100003 取模。
// 复杂度 O(N + M)。CSR 邻接表 + fread 快读 + 手工输出。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static const int MOD = 100003;

struct FastReader {
    static const int SZ = 1 << 21;
    int pos, len;
    char buf[SZ];
    FastReader() : pos(0), len(0) {}
    int get() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) { len = 0; return -1; }
        }
        return (unsigned char)buf[pos++];
    }
    bool nextInt(int &out) {
        int c = get();
        while (c != -1 && (c < '0' || c > '9') && c != '-') c = get();
        if (c == -1) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = get(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = get(); }
        out = neg ? -x : x;
        return true;
    }
};

int main() {
    static FastReader in;               // 2 MB 读缓冲放在静态区，避免爆栈
    int n = 0, m = 0;
    if (!in.nextInt(n)) return 0;
    in.nextInt(m);

    std::vector<int> eu((size_t)m), ev((size_t)m);
    std::vector<int> start((size_t)n + 2, 0);
    for (int i = 0; i < m; ++i) {
        int x = 0, y = 0;
        in.nextInt(x);
        in.nextInt(y);
        eu[(size_t)i] = x;
        ev[(size_t)i] = y;
        if (x >= 1 && x <= n) ++start[(size_t)x + 1];
        if (y >= 1 && y <= n) ++start[(size_t)y + 1];
    }
    for (int v = 1; v <= n; ++v) start[(size_t)v + 1] += start[(size_t)v];

    std::vector<int> cur(start.begin(), start.end());
    std::vector<int> adj((size_t)2 * (size_t)m);
    for (int i = 0; i < m; ++i) {
        int x = eu[(size_t)i], y = ev[(size_t)i];
        if (x < 1 || x > n || y < 1 || y > n) continue;
        adj[(size_t)cur[(size_t)x]++] = y;
        adj[(size_t)cur[(size_t)y]++] = x;
    }

    std::vector<int> dist((size_t)n + 1, -1);   // -1 = 未访问（非零哨兵，显式填充）
    std::vector<int> ways((size_t)n + 1, 0);
    std::vector<int> q((size_t)n + 1);
    int head = 0, tail = 0;
    dist[1] = 0;
    ways[1] = 1;
    q[(size_t)tail++] = 1;
    while (head < tail) {
        int u = q[(size_t)head++];
        const int nd = dist[(size_t)u] + 1;
        const int wu = ways[(size_t)u];
        for (int e = start[(size_t)u]; e < start[(size_t)u + 1]; ++e) {
            int v = adj[(size_t)e];
            if (dist[(size_t)v] < 0) {
                dist[(size_t)v] = nd;
                ways[(size_t)v] = wu;
                q[(size_t)tail++] = v;
            } else if (dist[(size_t)v] == nd) {
                int t = ways[(size_t)v] + wu;
                if (t >= MOD) t -= MOD;
                ways[(size_t)v] = t;
            }
        }
    }

    std::string out;
    out.reserve((size_t)n * 7);
    char buf[16];
    for (int i = 1; i <= n; ++i) {
        int val = (dist[(size_t)i] < 0) ? 0 : ways[(size_t)i];
        int len = 0;
        if (val == 0) {
            buf[len++] = '0';
        } else {
            char tmp[12];
            int t = 0;
            while (val > 0) { tmp[t++] = (char)('0' + val % 10); val /= 10; }
            while (t > 0) buf[len++] = tmp[--t];
        }
        buf[len++] = '\n';
        out.append(buf, (size_t)len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
