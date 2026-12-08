// UOJ #103 【APIO2014】Palindromes
// 回文自动机 (PAM / Eertree)：统计每种回文子串出现次数，ans = max(len * cnt)
// 标准题：读一行小写字符串，输出一个整数。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

namespace {

const int ALPHA = 26;
const size_t BUFSZ = 1u << 22;  // 4 MiB，足够容纳 1e6 级输入

inline bool isSpace(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\0';
}

}  // namespace

int main() {
    static char buf[BUFSZ];
    size_t got = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[got] = '\0';

    // 跳过前导空白，取出第一个 token，原位压紧到 buf[0..n)
    size_t st = 0;
    while (st < got && isSpace(buf[st])) ++st;
    int n = 0;
    for (size_t i = st; i < got; ++i) {
        if (isSpace(buf[i])) break;
        buf[n++] = buf[i];
    }
    if (n <= 0) return 0;

    // 节点 0: 长度为 -1 的奇根; 节点 1: 长度为 0 的偶根; 真实节点从 2 开始
    const int maxNodes = 2 * n + 3;
    std::vector<int> len(maxNodes, 0);
    std::vector<int> link(maxNodes, 0);
    std::vector<long long> cnt(maxNodes, 0);
    std::vector<int> nxt((size_t)maxNodes * ALPHA, 0);  // 0 表示无边

    len[0] = -1;
    link[0] = 0;
    len[1] = 0;
    link[1] = 0;

    int sz = 2;
    int last = 1;

    for (int i = 0; i < n; ++i) {
        const int c = buf[i] - 'a';

        int cur = last;
        while (true) {
            const int cl = len[cur];
            if (i - 1 - cl >= 0 && buf[i - 1 - cl] == buf[i]) break;
            cur = link[cur];
        }

        if (nxt[(size_t)cur * ALPHA + c] != 0) {
            last = nxt[(size_t)cur * ALPHA + c];
            ++cnt[last];
            continue;
        }

        const int now = sz++;
        len[now] = len[cur] + 2;
        nxt[(size_t)cur * ALPHA + c] = now;

        if (len[now] == 1) {
            link[now] = 1;
        } else {
            int p = link[cur];
            while (true) {
                const int pl = len[p];
                if (i - 1 - pl >= 0 && buf[i - 1 - pl] == buf[i]) break;
                p = link[p];
            }
            link[now] = nxt[(size_t)p * ALPHA + c];
        }

        cnt[now] = 1;
        last = now;
    }

    // 按长度从长到短把出现次数沿 fail 链上推
    for (int i = sz - 1; i >= 2; --i) {
        cnt[link[i]] += cnt[i];
    }

    long long ans = 0;
    for (int i = 2; i < sz; ++i) {
        ans = std::max(ans, cnt[i] * (long long)len[i]);
    }

    printf("%lld\n", ans);
    return 0;
}
