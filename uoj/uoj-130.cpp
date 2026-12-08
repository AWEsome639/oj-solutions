// UOJ #130 【NOI2015】荷马史诗
// 标准 I/O，非交互，无 SPJ。
// k 叉 Huffman：最小化 sum(w_i * depth_i)，并在最优前提下最小化最大深度。
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>

namespace {

struct Node {
    long long w;  // 权值
    int d;        // 子树高度（叶子为 0）
};

// 小根堆：先按 w 升序，w 相同按 d 升序（优先取浅的，才能压住最大深度）
struct Cmp {
    bool operator()(const Node &a, const Node &b) const {
        if (a.w != b.w) return a.w > b.w;
        return a.d > b.d;
    }
};

char ibuf[1 << 25];

}  // namespace

int main() {
    size_t len = fread(ibuf, 1, sizeof(ibuf) - 1, stdin);
    ibuf[len] = '\0';

    char *p = ibuf;
    while (*p && !(*p >= '0' && *p <= '9') && *p != '-') ++p;

    int n = 0, k = 0;
    {
        while (*p < '0' || *p > '9') ++p;
        while (*p >= '0' && *p <= '9') n = n * 10 + (*p++ - '0');
        while (*p < '0' || *p > '9') ++p;
        while (*p >= '0' && *p <= '9') k = k * 10 + (*p++ - '0');
    }

    std::priority_queue<Node, std::vector<Node>, Cmp> q;

    for (int i = 0; i < n; ++i) {
        long long w = 0;
        while (*p < '0' || *p > '9') ++p;
        while (*p >= '0' && *p <= '9') w = w * 10 + (*p++ - '0');
        Node t;
        t.w = w;
        t.d = 0;
        q.push(t);
    }

    // 补 0 权叶子，使 (n - 1) % (k - 1) == 0，这样每次恰好合并 k 个
    int pad = (k - 1 - (n - 1) % (k - 1)) % (k - 1);
    for (int i = 0; i < pad; ++i) {
        Node t;
        t.w = 0;
        t.d = 0;
        q.push(t);
    }

    long long ans = 0;
    while (q.size() > 1) {
        long long sw = 0;
        int sh = 0;
        for (int i = 0; i < k; ++i) {
            Node t = q.top();
            q.pop();
            sw += t.w;
            if (t.d > sh) sh = t.d;
        }
        ans += sw;
        Node t;
        t.w = sw;
        t.d = sh + 1;
        q.push(t);
    }

    printf("%lld\n%d\n", ans, q.top().d);
    return 0;
}
