// LOJ-6284 数列分块入门 8
// 每次操作：先输出 [l,r] 中等于 c 的个数，再把 [l,r] 全部赋值为 c。
// 这是「区间赋值 + 区间计数」的经典题，用珂朵莉树（ODT，std::map 存区间）：
//   map 键 = 区间左端点，值 = 该区间统一值。
//   操作时 split(l)、split(r+1) 把边界切开，遍历 [l,r+1) 内的区间累加长度计数，
//   再把这段整体删掉、插入一个统一值 c 的区间。
// 复杂度：每次操作新插入的区间数 = 1 + 至多 2 个 split，故总插入 O(n+操作数)；
//   每个被遍历的区间都会立刻被删除 ⇒ 遍历次数摊还 O(1)/次，总 O(n log n)。
#include <cstdio>
#include <map>

static int n;
static std::map<int, long long> mp;   // [key, next_key) 统一为 value；键 1..n+1

// 保证位置 x（1..n+1）是某个区间的左端点，返回指向它的迭代器
static std::map<int, long long>::iterator split(int x) {
    if (x > n) return mp.end();
    std::map<int, long long>::iterator it = mp.lower_bound(x);
    if (it != mp.end() && it->first == x) return it;
    --it;                                       // 此时 it->first < x
    long long v = it->second;
    return mp.emplace_hint(it, x, v);            // 在 it 前插入 [x, ...) = v
}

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
    n = (int)readInt();
    // 初值：相邻相等的合并成一个区间
    mp.emplace_hint(mp.end(), 1, readInt());
    for (int i = 2; i <= n; i++) {
        long long v = readInt();
        std::map<int, long long>::iterator last = mp.end();
        --last;
        if (last->second == v) continue;          // 与上一段相同则并入
        mp.emplace_hint(mp.end(), i, v);
    }
    for (int q = 1; q <= n; q++) {
        int l = (int)readInt(), r = (int)readInt();
        long long c = readInt();
        if (l < 1) l = 1;                          // 钳下标（题面样例里出现过 0）
        if (r > n) r = n;
        if (r < l) { puts("0"); continue; }
        std::map<int, long long>::iterator it = split(l);
        std::map<int, long long>::iterator jt = split(r + 1);
        long long cnt = 0;
        for (std::map<int, long long>::iterator i = it; i != jt; ++i) {
            if (i->second != c) continue;
            std::map<int, long long>::iterator nx = i;
            ++nx;
            int endPos = (nx == mp.end()) ? (n + 1) : nx->first;
            cnt += endPos - i->first;
        }
        mp.erase(it, jt);
        mp[l] = c;
        printf("%lld\n", cnt);
    }
    return 0;
}
