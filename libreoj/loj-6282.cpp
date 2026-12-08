// LOJ-6282 数列分块入门 6
// 单点插入、单点询问，数据随机生成。用「块状数组」（sqrt-list）：
// 维护若干 vector 块，每块目标长度 B；定位第 k 个元素时顺序累加块长，
// 插入即在该块内 vector::insert（O(B) 搬移），块长超过 2B 就对半劈开。
// n<=1e5，元素总数 <=2e5，B=700 时每次操作约 300+700 次基本操作。
#include <cstdio>
#include <vector>
#include <algorithm>

static const int B = 700;

struct BlockList {
    std::vector<std::vector<long long> > blk;

    void build(const std::vector<long long> &a) {
        blk.clear();
        for (size_t i = 0; i < a.size(); i += B)
            blk.push_back(std::vector<long long>(a.begin() + i, a.begin() + std::min(a.size(), i + B)));
    }
    // 找到第 k 个元素（1 下标）所在块与块内偏移；k = 总数+1 时返回末块末尾
    void locate(int k, int &b, int &off) const {
        for (b = 0; b < (int)blk.size(); b++) {
            if ((int)blk[b].size() >= k) { off = k - 1; return; }
            k -= (int)blk[b].size();
        }
        b = (int)blk.size() - 1;
        off = (int)blk[b].size();   // 追加到末尾
    }
    void insertBefore(int k, long long v) {
        int b, off;
        locate(k, b, off);
        blk[b].insert(blk[b].begin() + off, v);
        if ((int)blk[b].size() > 2 * B) {
            std::vector<long long> tail(blk[b].begin() + B, blk[b].end());
            blk[b].resize(B);
            blk.insert(blk.begin() + b + 1, std::move(tail));   // 后半劈成新块
        }
    }
    long long at(int k) const {
        int b, off;
        locate(k, b, off);
        return blk[b][off];
    }
};

static char buf[1 << 22];
static int bufLen, bufPos;
static inline int gc() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}
static inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

int main() {
    int n = (int)readInt();
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) a[i] = readInt();
    BlockList bl;
    bl.build(a);
    for (int q = 1; q <= n; q++) {
        int opt = (int)readInt();
        long long l = readInt();
        long long r = readInt();
        (void)readInt();
        if (opt == 0) bl.insertBefore((int)l, r);       // 在第 l 个数前插入 r
        else printf("%lld\n", bl.at((int)r));           // 询问 a_r
    }
    return 0;
}
