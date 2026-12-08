// LibreOJ #10060 「一本通 2.4 练习 3」单词（原题：TJOI 2013）
// 解法：AC 自动机
//   1) 所有单词建 Trie（稀疏孩子链表，省内存）；
//   2) BFS 求 fail 指针；
//   3) 每个单词各自走一遍自动机，经过的状态 cnt + 1；
//   4) 按逆 BFS 序沿 fail 边累加 cnt[fail[u]] += cnt[u]；
//   5) 单词 i 的答案 = cnt[单词 i 的终止结点]。
// 复杂度：时间 O(Σ|word|·σ)，σ=26（稀疏 Trie 逐孩子扫描），实际近似线性；
//         空间 O(Σ|word|)，约 26 MB（不用 26×10^6 的满转移表）。
#include <bits/stdc++.h>
using namespace std;

namespace {

constexpr int MAXN = 1000005;  // 结点上限 = 1 + Σ|word|
constexpr int MAXE = 1000005;  // 边上限 = 非根结点数

int head[MAXN];           // 结点 -> 首条出边
int failArr[MAXN];        // fail 指针
int cntArr[MAXN];         // 计数（先记前缀状态，后沿 fail 累加）
int to[MAXE];             // 边 -> 子结点
int nxt[MAXE];            // 边 -> 同结点下一条出边
unsigned char ech[MAXE];  // 边上的字符（0..25）
int ecnt;                 // 边数
int q[MAXN];              // BFS 队列 / BFS 序

int startPos[205], wordLen[205], endNode[205];  // 每个单词的起点、长度、终止结点
char wordBuf[MAXN];                             // 所有单词首尾相接存储

struct FastReader {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx, size;
    FastReader() : idx(0), size(0) {}
    int read() {
        if (idx >= size) {
            size = static_cast<int>(fread(buf, 1, SZ, stdin));
            idx = 0;
            if (size <= 0) return -1;
        }
        return static_cast<unsigned char>(buf[idx++]);
    }
    int nextInt() {
        int c = read();
        while (c != -1 && (c < '0' || c > '9')) c = read();
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = read();
        }
        return x;
    }
    // 读一个仅含小写字母的单词写入 out，返回长度
    int nextWord(char* out) {
        int c = read();
        while (c != -1 && (c < 'a' || c > 'z')) c = read();
        int len = 0;
        while (c >= 'a' && c <= 'z') {
            out[len++] = static_cast<char>(c);
            c = read();
        }
        return len;
    }
};

inline int findChild(int u, unsigned char c) {
    for (int e = head[u]; e != -1; e = nxt[e]) {
        if (ech[e] == c) return to[e];
    }
    return -1;
}

}  // namespace

int main() {
    FastReader in;
    int n = in.nextInt();
    if (n <= 0) return 0;

    head[0] = -1;
    int tot = 0;  // 当前最大结点编号，根为 0
    int bufPos = 0;

    // ---------- 建 Trie ----------
    for (int i = 0; i < n; ++i) {
        startPos[i] = bufPos;
        int len = in.nextWord(wordBuf + bufPos);
        wordLen[i] = len;
        int u = 0;
        for (int k = 0; k < len; ++k) {
            unsigned char c = static_cast<unsigned char>(wordBuf[bufPos + k] - 'a');
            int v = findChild(u, c);
            if (v < 0) {
                v = ++tot;
                head[v] = -1;
                to[ecnt] = v;
                ech[ecnt] = c;
                nxt[ecnt] = head[u];
                head[u] = ecnt;
                ++ecnt;
            }
            u = v;
        }
        endNode[i] = u;
        bufPos += len;
    }

    // ---------- BFS 求 fail ----------
    int qt = 0;
    for (int e = head[0]; e != -1; e = nxt[e]) {
        failArr[to[e]] = 0;
        q[qt++] = to[e];
    }
    for (int qh = 0; qh < qt; ++qh) {
        int v = q[qh];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            unsigned char c = ech[e];
            int f = failArr[v];
            int w = findChild(f, c);
            while (w < 0 && f != 0) {
                f = failArr[f];
                w = findChild(f, c);
            }
            failArr[u] = (w < 0 ? 0 : w);
            q[qt++] = u;
        }
    }

    // ---------- 每个单词自己走自动机，状态计数 ----------
    for (int i = 0; i < n; ++i) {
        int v = 0;
        const char* s = wordBuf + startPos[i];
        int len = wordLen[i];
        for (int k = 0; k < len; ++k) {
            unsigned char c = static_cast<unsigned char>(s[k] - 'a');
            for (;;) {
                int w = findChild(v, c);
                if (w >= 0) {
                    v = w;
                    break;
                }
                if (v == 0) break;
                v = failArr[v];
            }
            ++cntArr[v];
        }
    }

    // ---------- 逆 BFS 序沿 fail 树累加 ----------
    for (int i = qt - 1; i >= 0; --i) {
        int u = q[i];
        cntArr[failArr[u]] += cntArr[u];
    }

    for (int i = 0; i < n; ++i) {
        printf("%d\n", cntArr[endNode[i]]);
    }
    return 0;
}
