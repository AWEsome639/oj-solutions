// UOJ #764 【NOI2022】众数
// 模型：值域线段树（计数）+ 沿重支下降求众数；op4 破坏性线段树 merge；
//       op2 的「末尾元素」由每条序列一条双向链表分块栈提供。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

static inline int rdint() {           // stdin 快读
    static char buf[1 << 16];
    static int pos = 0, len = 0;
    int c;
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        c = buf[pos++];
        if (c >= '0' && c <= '9') break;
    }
    int x = c - '0';
    for (;;) {
        if (pos == len) {
            len = (int)fread(buf, 1, sizeof(buf), stdin);
            pos = 0;
            if (len <= 0) return x;
        }
        c = buf[pos++];
        if (c < '0' || c > '9') return x;
        x = x * 10 + (c - '0');
    }
}

// ---------- 计数线段树（值域 [1,V]） ----------
static int V = 1;
static vector<int> lc, rc, sm;
static int nodeCnt = 0;
static size_t nodeCap = 0;

static inline int newNode() {
    if ((size_t)++nodeCnt >= nodeCap) abort();   // 超限：硬中止
    lc[nodeCnt] = 0; rc[nodeCnt] = 0; sm[nodeCnt] = 0;
    return nodeCnt;
}

static int insertRec(int node, int l, int r, int pos, int d) {
    if (!node) node = newNode();
    sm[node] += d;
    if (l == r) return node;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[node] = insertRec(lc[node], l, mid, pos, d);
    else            rc[node] = insertRec(rc[node], mid + 1, r, pos, d);
    return node;
}

static int mergeRec(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    sm[a] += sm[b];
    lc[a] = mergeRec(lc[a], lc[b]);
    rc[a] = mergeRec(rc[a], rc[b]);
    return a;
}

// ---------- 双向链表分块栈（提供末尾元素 / O(1) 拼接） ----------
static const int CH = 16;
static vector<int> arena;                       // 块内元素池：块 c 的数组 = arena[c*CH .. ]
struct Chunk { int prev, next, sz; };
static vector<Chunk> ck;
static vector<int> freeChunks;
static int chunkCnt = 0;

static int allocChunk() {
    int c;
    if (!freeChunks.empty()) { c = freeChunks.back(); freeChunks.pop_back(); }
    else {
        c = chunkCnt++;
        ck.push_back(Chunk{-1, -1, 0});
        arena.resize((size_t)chunkCnt * CH);
    }
    ck[c].prev = ck[c].next = -1; ck[c].sz = 0;
    return c;
}
static inline void freeChunk(int c) { freeChunks.push_back(c); }

// ---------- 序列 ----------
static vector<int> head, tail, len, root;

static inline void chkObj(int x) { if (x < 1 || x > V) abort(); }   // 越界即中止（题面保证 [1,n+q]）
static inline void chkVal(int y) { if (y < 1 || y > V) abort(); }

static inline void pushVal(int x, int y) {
    chkObj(x); chkVal(y);
    int t = tail[x];
    if (t == -1) {
        t = allocChunk();
        head[x] = tail[x] = t;
    } else if (ck[t].sz == CH) {
        int c = allocChunk();
        ck[c].prev = t; ck[t].next = c; tail[x] = t = c;
    }
    arena[(size_t)t * CH + ck[t].sz] = y;
    ck[t].sz++;
    len[x]++;
    root[x] = insertRec(root[x], 1, V, y, 1);
}

static inline void popVal(int x) {
    chkObj(x);
    int t = tail[x];
    if (t == -1) abort();                        // 不应发生
    int v = arena[(size_t)t * CH + (ck[t].sz - 1)];
    ck[t].sz--;
    len[x]--;
    root[x] = insertRec(root[x], 1, V, v, -1);
    if (ck[t].sz == 0) {
        int p = ck[t].prev;
        if (p == -1) head[x] = tail[x] = -1;
        else { tail[x] = p; ck[p].next = -1; }
        freeChunk(t);
    }
}

int main() {
    int n = rdint(), q = rdint();
    if (n < 0 || q < 0) return 0;
    V = n + q;
    if (V < 1) V = 1;

    size_t maxNodes = (size_t)(n + q) * 24 + 1024;   // 上限护栏（越界 abort）
    lc.assign(maxNodes, 0); rc.assign(maxNodes, 0); sm.assign(maxNodes, 0);
    nodeCap = maxNodes;
    nodeCnt = 0;

    head.assign(V + 2, -1); tail.assign(V + 2, -1);
    len.assign(V + 2, 0);   root.assign(V + 2, 0);
    arena.reserve(1 << 16);

    for (int i = 1; i <= n; i++) {
        int l = rdint();
        if (l < 0) abort();
        for (int j = 0; j < l; j++) pushVal(i, rdint());
    }

    vector<int> cur, seqs;
    string out;
    out.reserve(1 << 20);
    char tmp[16];

    for (int qi = 0; qi < q; qi++) {
        int op = rdint();
        if (op == 1) {
            int x = rdint(), y = rdint();
            pushVal(x, y);
        } else if (op == 2) {
            int x = rdint();
            popVal(x);
        } else if (op == 4) {
            int x1 = rdint(), x2 = rdint(), x3 = rdint();
            chkObj(x1); chkObj(x2); chkObj(x3);
            if (x1 == x2) abort();
            if (!len[x1] && !len[x2]) {              // 题面保证结果非空? 不保证 —— 保守处理
                head[x3] = tail[x3] = -1;
            } else if (!len[x1]) {
                head[x3] = head[x2]; tail[x3] = tail[x2];
            } else if (!len[x2]) {
                head[x3] = head[x1]; tail[x3] = tail[x1];
            } else {
                ck[tail[x1]].next = head[x2];
                ck[head[x2]].prev = tail[x1];
                head[x3] = head[x1]; tail[x3] = tail[x2];
            }
            len[x3] = len[x1] + len[x2];
            root[x3] = mergeRec(root[x1], root[x2]);
            head[x1] = tail[x1] = -1; len[x1] = 0; root[x1] = 0;
            head[x2] = tail[x2] = -1; len[x2] = 0; root[x2] = 0;
        } else if (op == 3) {
            int m = rdint();
            if (m < 0) abort();
            cur.resize(m); seqs.resize(m);
            long long T = 0;
            for (int i = 0; i < m; i++) {
                int x = rdint();
                chkObj(x);
                seqs[i] = x;
                cur[i] = root[x];
                T += len[x];
            }
            int ans = -1;
            if (T > 0) {
                int l = 1, r = V;
                long long tot = T;                       // 当前子树内的计数和（初始 = 全局 T）
                while (l < r) {
                    int mid = (l + r) >> 1;
                    long long SL = 0;
                    for (int i = 0; i < m; i++) if (cur[i]) SL += sm[lc[cur[i]]];
                    // 关键：子支计数取当前节点的左右支（SL / tot-SL），阈值始终用全局 T
                    if (2 * SL > T) {                    // 答案只可能在左
                        for (int i = 0; i < m; i++) cur[i] = cur[i] ? lc[cur[i]] : 0;
                        tot = SL; r = mid;
                    } else if (2 * (tot - SL) > T) {     // 只可能在右
                        for (int i = 0; i < m; i++) cur[i] = cur[i] ? rc[cur[i]] : 0;
                        tot -= SL; l = mid + 1;
                    } else { ans = -1; break; }
                }
                if (l == r) ans = l;
            }
            int t = 0;
            if (ans < 0) { tmp[t++] = '-'; tmp[t++] = '1'; }
            else { char b[12]; int bl = 0; int a = ans; while (a) { b[bl++] = char('0' + a % 10); a /= 10; } while (bl) tmp[t++] = b[--bl]; }
            tmp[t++] = '\n';
            out.append(tmp, t);
        } else abort();                                   // 非法操作类型
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
