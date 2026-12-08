// UOJ #552 【UNR #4】同构判定鸭
// 模型：f_G(S) = 图中与 S 匹配的路径条数。u_S[v] = 匹配 S 且终止于 v 的路径数，
//   u_eps = 全 1，u_{S c}[w] = sum_{v} u_S[v] * A_c[v][w]，f(S) = sum_v u_S[v]。
// 两张图比较 d_S = (u^1_S, u^2_S)，f 差 = sum(u1)-sum(u2)。
// 关键引理（线性表示）：令 W_k = span{ x_S : |S| <= k }（x_S 为拼接向量）。
//   若 W_k = W_{k-1} 则该层起闭合，之后不再增长；dim W_0 = 1 且 dim <= n1+n2。
//   若所有 |S| <= n1+n2-1 都是好串，则 W_{n1+n2-1} ⊆ 1^perp（dim <= n1+n2-1），
//   故必在某一层停止增长 => 全体好串 => Same。因此答案长度 <= n1+n2-1。
// 求最短坏串：按长度分层的 BFS，状态 = (u1,u2) 向量对，同状态合并（只留首次出现的串），
//   层内按字典序生成（父串字典序 × 字母 a..z），首个 f 差 != 0 的状态即为答案。
// 取模：两个大素数（p1=1e9+7, p2=1e9+9）保证不误判；找到的坏串 f != 0 (mod p) 即严格非零。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

typedef unsigned long long u64;
typedef uint32_t u32;

static const u32 P1 = 1000000007u;
static const u32 P2 = 1000000009u;

static int n1, m1, n2, m2;
// 每条边：起点、终点、字母
struct Edge { int v, w, c; };
static std::vector<Edge> E1, E2;
// 按字母分组的边下标
static std::vector<int> G1[26], G2[26];
static int D; // n1+n2

// 状态：两套模下的向量，长度 D（前 n1 个为图 1，后 n2 个为图 2）
struct StateVec { u32 a1[1024], a2[1024]; };

static inline u64 mix64(u64 x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33; return x;
}

// 哈希 + 求和校验
static inline void hashState(const u32* v1, const u32* v2, int d, u64& h) {
    u64 s = 0x9e3779b97f4a7c15ULL;
    for (int i = 0; i < d; i++) {
        s = (s ^ mix64((u64)v1[i] + (u64)i * 0x1000193ULL)) * 0x100000001b3ULL;
        s = (s ^ mix64((u64)v2[i] + (u64)i * 0x1000193ULL + 1234567ULL)) * 0x100000001b3ULL;
    }
    h = s;
}

// 求 f 差（两套模），返回是否非零
static inline bool badScale(const u32* v1, const u32* v2, int d) {
    u64 s1 = 0, s2 = 0, t1 = 0, t2 = 0;
    for (int i = 0; i < n1; i++) { s1 += v1[i]; s2 += v2[i]; }
    for (int i = n1; i < d; i++) { t1 += v1[i]; t2 += v2[i]; }
    u64 d1 = (s1 % P1 + P1 - t1 % P1) % P1;
    u64 d2 = (s2 % P2 + P2 - t2 % P2) % P2;
    return d1 != 0 || d2 != 0;
}

static void die(const char* msg) {
    std::fprintf(stderr, "FATAL: %s\n", msg);
    std::abort();
}

static inline int readInt() {
    int x;
    if (scanf("%d", &x) != 1) die("bad int");
    return x;
}
static inline int readLetter() {
    char buf[8];
    if (scanf("%7s", buf) != 1) die("bad letter");
    if (buf[0] < 'a' || buf[0] > 'z' || (buf[1] != 0 && buf[1] != '\r')) die("bad letter range");
    return buf[0] - 'a';
}

int main() {
    n1 = readInt(); m1 = readInt();
    if (n1 < 1 || n1 > 500 || m1 < 0 || m1 > 3000) die("n1/m1 out of range");
    E1.reserve(m1);
    for (int i = 0; i < m1; i++) {
        int x = readInt(), y = readInt(), c = readLetter();
        if (x < 1 || x > n1 || y < 1 || y > n1 || x == y) die("edge out of range / self loop");
        E1.push_back(Edge{x - 1, y - 1, c});
        G1[c].push_back(i);
    }
    n2 = readInt(); m2 = readInt();
    if (n2 < 1 || n2 > 500 || m2 < 0 || m2 > 3000) die("n2/m2 out of range");
    E2.reserve(m2);
    for (int i = 0; i < m2; i++) {
        int x = readInt(), y = readInt(), c = readLetter();
        if (x < 1 || x > n2 || y < 1 || y > n2 || x == y) die("edge out of range / self loop");
        E2.push_back(Edge{x - 1, y - 1, c});
        G2[c].push_back(i);
    }
    D = n1 + n2;
    if (D > 1000) die("D too large");
    int Lmax = n1 + n2 - 1; // 引理给出的答案长度上界

    // 第 0 层：全 1
    std::vector<std::vector<u32>> cur1, cur2; // 每状态两套模的向量
    cur1.push_back(std::vector<u32>(D, 1));
    cur2.push_back(std::vector<u32>(D, 1));

    std::vector<std::vector<int>> parIdx;   // 每层：父状态在上一层的下标
    std::vector<std::vector<unsigned char>> parCh; // 每层：边字母
    parIdx.push_back(std::vector<int>(1, -1));
    parCh.push_back(std::vector<unsigned char>(1, 0));

    std::vector<u64> seen; seen.reserve(1 << 16);
    // 简单开放寻址哈希表（u64 键）
    size_t tblCap = 1 << 17, tblCnt = 0;
    std::vector<u64> tblKey(tblCap, 0);
    std::vector<char> tblUsed(tblCap, 0);
    auto tblGrow = [&]() {
        size_t nc = tblCap * 2;
        std::vector<u64> nk(nc, 0);
        std::vector<char> nu(nc, 0);
        for (size_t i = 0; i < tblCap; i++) if (tblUsed[i]) {
            size_t h = (size_t)(mix64(tblKey[i])) & (nc - 1);
            while (nu[h]) h = (h + 1) & (nc - 1);
            nu[h] = 1; nk[h] = tblKey[i];
        }
        tblKey.swap(nk); tblUsed.swap(nu); tblCap = nc;
    };
    auto tblInsert = [&](u64 key) -> bool { // true = 新插入
        if ((tblCnt + 1) * 2 > tblCap) tblGrow();
        size_t h = (size_t)(mix64(key)) & (tblCap - 1);
        while (tblUsed[h]) { if (tblKey[h] == key) return false; h = (h + 1) & (tblCap - 1); }
        tblUsed[h] = 1; tblKey[h] = key; tblCnt++;
        return true;
    };

    std::vector<u32> nv1(D), nv2(D), bv1(D), bv2(D);
    std::vector<int> bestIdx; std::vector<unsigned char> bestCh;

    for (int L = 1; L <= Lmax; L++) {
        std::vector<std::vector<u32>> nx1, nx2;
        std::vector<int> px; std::vector<unsigned char> pc;
        nx1.reserve(cur1.size()); nx2.reserve(cur1.size());
        bool found = false;
        for (size_t si = 0; si < cur1.size() && !found; si++) {
            const u32* c1 = cur1[si].data();
            const u32* c2 = cur2[si].data();
            for (int c = 0; c < 26 && !found; c++) {
                // 图 1
                std::fill(nv1.begin(), nv1.end(), 0);
                std::fill(nv2.begin(), nv2.end(), 0);
                for (size_t k = 0; k < G1[c].size(); k++) {
                    const Edge& e = E1[G1[c][k]];
                    nv1[e.w] = (u32)((nv1[e.w] + (u64)c1[e.v]) % P1);
                    nv2[e.w] = (u32)((nv2[e.w] + (u64)c2[e.v]) % P2);
                }
                for (size_t k = 0; k < G2[c].size(); k++) {
                    const Edge& e = E2[G2[c][k]];
                    int idx = n1 + e.w;
                    int src = n1 + e.v;
                    nv1[idx] = (u32)((nv1[idx] + (u64)c1[src]) % P1);
                    nv2[idx] = (u32)((nv2[idx] + (u64)c2[src]) % P2);
                }
                if (badScale(nv1.data(), nv2.data(), D)) {
                    // 记录答案串：沿父链回溯
                    std::vector<unsigned char> ans;
                    ans.push_back((unsigned char)c);
                    int idx = (int)si;
                    for (int lev = L - 1; lev >= 1; lev--) {
                        ans.push_back(parCh[lev][idx]);
                        idx = parIdx[lev][idx];
                    }
                    std::reverse(ans.begin(), ans.end());
                    std::vector<char> out; out.reserve(ans.size() + 2);
                    for (size_t t = 0; t < ans.size(); t++) out.push_back((char)('a' + ans[t]));
                    out.push_back(0);
                    printf("%s\n", out.data());
                    found = true;
                } else {
                    u64 h;
                    hashState(nv1.data(), nv2.data(), D, h);
                    if (tblInsert(h)) {
                        nx1.push_back(nv1);
                        nx2.push_back(nv2);
                        px.push_back((int)si);
                        pc.push_back((unsigned char)c);
                    }
                }
            }
        }
        if (found) return 0;
        parIdx.push_back(px);
        parCh.push_back(pc);
        cur1.swap(nx1);
        cur2.swap(nx2);
        if (cur1.empty()) break; // 没有新状态，后续不可能再出现坏串
    }
    printf("Same\n");
    return 0;
}
