// UOJ #41 【清华集训2014】矩阵变换
//
// 题意：给定 N 行 M 列矩阵（M > N），每行中 1..N 各恰好出现一次、其余为 0，
// 每列中每个 1..N 的数至多出现一次。对每一行选取一个非零数 x_i，把该位置
// 及其右侧的所有数都改成 x_i（即该行从选取处起变为 x_i 的后缀）。要求操作后
// 仍满足“每列中每个 1..N 的数至多出现一次”。输出每行选取的数（必为 1..N 的
// 一个排列），无解输出任意卖萌表情。
//
// 做法（等价于稳定婚姻 / Gale-Shapley）：
//   记 p_i 为第 i 行选取的位置，x_i = A[i][p_i]。操作后第 i 行中原本位于
//   r < p_i 处的数保留，r >= p_i 处的数全部被 x_i 占据。
//   于是值 v 只可能出现在：拥有者 t（位置 q_v = p_t，占据后缀 [q_v, M]），
//   以及其他行 i 中位置 r = pos_i(v) < p_i 的那一个（保留）。
//   冲突当且仅当存在 i != t 满足：pos_i(v) < p_i 且 pos_i(v) >= q_v。
//   把“行 i 匹配到值 v”看作婚姻：行按出现位置从左到右偏好值（越靠左越喜欢），
//   值按出现位置从右到左偏好行（越靠右越喜欢）。则 (i,v) 构成阻塞对当且仅当
//   pos_i(v) < p_i 且 pos_i(v) > q_v；而等号 pos_i(v) = p_i 意味着 x_i = v、
//   pos_i(v) = q_v 意味着 i 与拥有者同列，均被输入性质排除。故
//   “合法解 <=> 完美稳定匹配”。每行都含全部 N 个值 ⇒ 偏好表完整 ⇒
//   Gale-Shapley 必得完美匹配，即合法输入恒有解；表情分支仅作防御。
//
//   复杂度：每组 O(N*M + N^2)，N < 200，M < 400，T < 50，1 s 内轻松通过。

#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 205;   // N < 200
const int MAXQ = MAXN * MAXN + MAXN;

// fread 高速读入（输入最大约 4e6 个整数，必须优化）
struct FastReader {
    static const int SZ = 1 << 22;
    int len, pos;
    char buf[SZ];
    FastReader() : len(0), pos(0) {}
    inline int gc() {
        if (pos == len) {
            len = static_cast<int>(fread(buf, 1, SZ, stdin));
            pos = 0;
            if (len <= 0) return -1;
        }
        return buf[pos++];
    }
    // 题目数据均为非负整数；返回 false 表示 EOF
    bool readInt(int &out) {
        int c = gc();
        while (c != -1 && (c < '0' || c > '9')) c = gc();
        if (c == -1) return false;
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        out = x;
        return true;
    }
};

int pos[MAXN][MAXN];    // pos[row][value]：value 在 row 中的列号（0 起）
int pref[MAXN][MAXN];   // pref[row][k]：该行按列号升序的第 k 个值（= 行的偏好表）
int plen[MAXN];
int ptr[MAXN];
int matchRow[MAXN];
int matchVal[MAXN + 1];
int que[MAXQ];

}  // namespace

int main() {
    FastReader in;
    int T;
    if (!in.readInt(T)) return 0;

    // 输出缓冲
    static char outBuf[1 << 16];
    int outLen = 0;
    auto putInt = [&](int x) {
        char tmp[12];
        int n = 0;
        if (x == 0) tmp[n++] = '0';
        while (x > 0) { tmp[n++] = static_cast<char>('0' + x % 10); x /= 10; }
        while (n > 0) {
            if (outLen == static_cast<int>(sizeof(outBuf))) {
                fwrite(outBuf, 1, outLen, stdout);
                outLen = 0;
            }
            outBuf[outLen++] = tmp[--n];
        }
    };
    auto putStr = [&](const char *s) {
        while (*s) {
            if (outLen == static_cast<int>(sizeof(outBuf))) {
                fwrite(outBuf, 1, outLen, stdout);
                outLen = 0;
            }
            outBuf[outLen++] = *s++;
        }
    };

    for (int tc = 0; tc < T; ++tc) {
        int N = 0, M = 0;
        if (!in.readInt(N)) break;
        in.readInt(M);

        for (int i = 0; i < N; ++i) plen[i] = 0;
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                int v = 0;
                in.readInt(v);
                if (v != 0) {
                    pos[i][v] = j;
                    // 列号从左到右扫描，故 pref 天然按位置升序
                    pref[i][plen[i]++] = v;
                }
            }
        }

        // Gale-Shapley：行主动按“越靠左越优先”的顺序求婚，
        // 值 v 保留“出现位置最靠右”的那个求婚者。
        for (int i = 0; i < N; ++i) {
            matchRow[i] = -1;
            ptr[i] = 0;
        }
        for (int v = 1; v <= N; ++v) matchVal[v] = -1;

        int head = 0, tail = 0;
        for (int i = 0; i < N; ++i) que[tail++] = i;

        bool ok = true;
        while (head < tail) {
            const int i = que[head++];
            if (matchRow[i] != -1) continue;
            while (ptr[i] < plen[i]) {
                const int v = pref[i][ptr[i]++];
                const int t = matchVal[v];
                if (t == -1) {
                    matchVal[v] = i;
                    matchRow[i] = v;
                    break;
                }
                if (pos[i][v] > pos[t][v]) {   // v 更喜欢出现得更靠右的行
                    matchRow[t] = -1;
                    matchVal[v] = i;
                    matchRow[i] = v;
                    que[tail++] = t;          // t 重新自由，继续求婚
                    break;
                }
            }
            if (matchRow[i] == -1) {          // 偏好表用尽仍单着
                ok = false;
                break;
            }
        }

        if (!ok) {
            putStr("(^o^)/\n");
        } else {
            for (int i = 0; i < N; ++i) {
                putInt(matchRow[i]);
                putStr(i + 1 < N ? " " : "\n");
            }
        }
    }
    if (outLen > 0) fwrite(outBuf, 1, outLen, stdout);
    return 0;
}
