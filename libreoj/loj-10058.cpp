// LibreOJ #10058 「一本通 2.4 练习 1」玄武密码（JSOI 2012）
// 算法：AC 自动机（trie + fail 指针）+ 在 fail 树上按反 BFS 序传播匹配标记
//
// 为什么这样做（自己推的）：
//   1) 建 trie，每个文字段的每个前缀对应 trie 上唯一结点；答案就是「该段路径上
//      最深的、其代表串在母串中出现过的结点」的深度。
//   2) fail[v] = v 代表串的最长真后缀，且它也是某个模式串的前缀（即 trie 结点）。
//      沿 fail 链走一遍得到 v 的全部「是某前缀的后缀」结点。
//   3) 母串扫一遍：每个位置落到结点 u（当前最长可匹配前缀）。此时 u 的整条 fail
//      链上的结点都出现过——但逐位置跳 fail 太慢：fail 链长 ≤ 段长 ≤ 100，
//      而 N ≤ 1e7 ⇒ 最坏 1e9 步，必然超时。
//   4) 所以把「跳链」换成「离线聚合」：扫描时给每个结点只打一个 hit 标记（O(1)/字符），
//      之后按 BFS 序的逆序扫一遍，做 hit[fail[v]] |= hit[v]。正确性：fail[v] 的深度
//      严格小于 v 的深度，BFS 序按深度不减排列 ⇒ 逆序处理 v 时，所有 fail 指向 v
//      的结点（都比 v 深，在 BFS 序里更靠后、在逆序里更早）已经把自己的标记推给了 v。
//      每个结点只被处理一次，总代价 O(状态数)。
//   5) 复杂度：时间 O(N + Σlen + 4·状态数)，空间 O(状态数)。
//      状态数 = 1 + trie 点数 ≤ 1 + Σlen。
//
// 注意：不做任何“静默 clamp”；答案不截断、不取 min(max(…)) 之类的掩盖写法。

#include <bits/stdc++.h>
using namespace std;

namespace {

const int ALPHA = 4;  // E S W N

int ID[256];  // 字符 -> 0..3

// 统一的下标助手：结点号恒非负，索引一律转 size_t，避免有符号/无符号混用
inline size_t at(int v, int c) { return static_cast<size_t>(v) * ALPHA + static_cast<size_t>(c); }
inline size_t ix(int v) { return static_cast<size_t>(v); }

// 整份输入一次读入：N 可达 1e7，逐字符 getchar 的锁/函数调用开销不可忽视
char *ibuf = nullptr;
size_t ipos = 0, ilen = 0;

void readAllInput() {
    size_t cap = 1u << 22;
    char *b = static_cast<char *>(malloc(cap));
    if (!b) { fputs("alloc fail\n", stderr); exit(1); }
    size_t n = 0;
    for (;;) {
        if (n + 1 >= cap) {
            cap <<= 1;
            char *nb = static_cast<char *>(realloc(b, cap));
            if (!nb) { fputs("alloc fail\n", stderr); exit(1); }
            b = nb;
        }
        size_t r = fread(b + n, 1, cap - n - 1, stdin);
        if (r == 0) break;
        n += r;
    }
    b[n] = '\0';
    ibuf = b;
    ilen = n;
}

inline bool isBlank(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

inline void skipBlank() {
    while (ipos < ilen && isBlank(ibuf[ipos])) ++ipos;
}

inline int readInt() {
    skipBlank();
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

// 从当前 ipos 起到输入末尾的「非空白字符总数」= 所有文字段长度之和
// 用来一次性分配 trie 空间：状态数 ≤ 1 + Σlen，避免 vector 反复扩容（实测扩容
// 那一版在 Σlen=1e7 时峰值 428MB / 2.26s，预分配后明显下降）
size_t countTokenChars() {
    size_t cnt = 0;
    for (size_t i = ipos; i < ilen; ++i)
        if (!isBlank(ibuf[i])) ++cnt;
    return cnt;
}

}  // namespace

int main() {
    ID[(int)'E'] = 0;
    ID[(int)'S'] = 1;
    ID[(int)'W'] = 2;
    ID[(int)'N'] = 3;

    readAllInput();

    int N = readInt();
    int M = readInt();

    // 母串直接在输入缓冲区里开窗，不复制（省一次 1e7 的拷贝）
    skipBlank();
    const char *S = ibuf + ipos;
    ipos += static_cast<size_t>(N);

    // 预留空间：结点 0 是根，最多 1 + Σlen 个结点
    size_t capNodes = countTokenChars() + 1;
    vector<int> goBuf(capNodes * ALPHA, -1);  // go[ALPHA*v + c]，-1 = 无边
    vector<int> failBuf(capNodes, 0);        // fail[v]
    vector<unsigned char> hitBuf(capNodes, 0);  // hit[v]：v 代表的串是否出现在母串
    int *go = goBuf.data();
    int *fail = failBuf.data();
    unsigned char *hit = hitBuf.data();
    int nodes = 1;

    vector<int> patStart(ix(M)), patLen(ix(M));
    for (int i = 0; i < M; ++i) {
        skipBlank();
        int st = static_cast<int>(ipos);
        int v = 0;
        while (ipos < ilen && !isBlank(ibuf[ipos])) {
            int c = ID[(int)ibuf[ipos]];
            int nx = go[at(v, c)];
            if (nx < 0) {
                nx = nodes++;
                go[at(v, c)] = nx;
                fail[ix(nx)] = 0;
                hit[ix(nx)] = 0;
            }
            v = nx;
            ++ipos;
        }
        patStart[ix(i)] = st;
        patLen[ix(i)] = static_cast<int>(ipos) - st;
    }

    // ---------- BFS 建 fail，同时把缺边补成自动机转移（go 变完整 DFA） ----------
    // 补边后母串扫描每字符严格 O(1)，无需再沿 fail 回溯
    vector<int> order(ix(nodes));
    int *ord = order.data();
    ord[0] = 0;                    // 根在 BFS 序首位（反 BFS 传播时最后处理，等价空操作）
    size_t qt = 1;
    for (int c = 0; c < ALPHA; ++c) {        // 深度 1：fail 恒为根，缺边补 0
        int u = go[at(0, c)];
        if (u < 0) {
            go[at(0, c)] = 0;
        } else {
            fail[ix(u)] = 0;
            ord[qt++] = u;
        }
    }
    for (size_t qh = 1; qh < qt; ++qh) {
        int v = ord[qh];
        int *gv = go + at(v, 0);
        const int *gf = go + at(fail[ix(v)], 0);  // fail 块整块读一次，省 3 次随机访存
        for (int c = 0; c < ALPHA; ++c) {
            int u = gv[c];
            if (u < 0) {
                gv[c] = gf[c];                    // 缺边补成自动机转移
            } else {
                fail[ix(u)] = gf[c];
                ord[qt++] = u;
            }
        }
    }

    // ---------- 扫母串，只给落点打标记 ----------
    int u = 0;
    for (int i = 0; i < N; ++i) {
        u = go[at(u, ID[(int)S[i]])];
        hit[ix(u)] = 1;
    }

    // ---------- 反 BFS 序在 fail 树上聚合标记 ----------
    for (size_t k = qt; k-- > 0;) {
        int v = ord[k];
        if (hit[ix(v)]) hit[ix(fail[ix(v)])] = 1;
    }

    // ---------- 逐段沿 trie 路径走，最后一个 hit 的深度就是答案 ----------
    string out;
    out.reserve(ix(M) * 4);
    char tmp[12];
    for (int i = 0; i < M; ++i) {
        const char *p = ibuf + patStart[ix(i)];
        int len = patLen[ix(i)];
        int v = 0, ans = 0;
        for (int j = 0; j < len; ++j) {
            v = go[at(v, ID[(int)p[j]])];
            if (!hit[ix(v)]) break;
            ++ans;
        }
        int k = 0;
        do { tmp[k++] = static_cast<char>('0' + ans % 10); ans /= 10; } while (ans);
        while (k) out.push_back(tmp[--k]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
