// UOJ #676 【NOI2021】量子通信
// 提交形态：普通题（gen 函数抄入程序，无 grader / checker）
// 做法：256 bit 切成 16 块 x 16 bit；若存在单词与询问串距离 <= 15，
//       则 16 块中必有一块距离为 0（鸽巢：16*1 > 15）。
//       故每块按 16 bit 值计数排序建索引，查询枚举 16 个精确命中桶取候选，
//       再验完整 256 bit 距离 <= k。
#include <cstdio>
#include <cstring>

static const int MAXN = 400005;

typedef unsigned long long ull;

// ---------------- 官方 gen.cpp（原样） ----------------
static ull myRand(ull &k1, ull &k2) {
    ull k3 = k1, k4 = k2;
    k1 = k4;
    k3 ^= (k3 << 23);
    k2 = k3 ^ k4 ^ (k3 >> 17) ^ (k4 >> 26);
    return k2 + k4;
}
// ------------------------------------------------------

static ull W[MAXN][4];          // 单词的 256 bit，按 4 个 64 bit 存
static int head[16][65537];     // head[b][v] = 第 b 块的块值 v 的起始下标
static int ids[16][MAXN];       // 第 b 块按块值分桶后的单词编号
static int cbuf[65536];
static int cur[65536];

static char inbuf[1 << 24];
static char outbuf[1 << 19];

static int hexv(int c) { return c <= '9' ? c - '0' : c - 'A' + 10; }

int main() {
    size_t len = fread(inbuf, 1, sizeof(inbuf), stdin);
    char *p = inbuf;
    char *end = inbuf + len;

    // 读一个非负整数（a1/a2 可达 2^64-1，按 ull 累加，溢出即模 2^64）
    struct Reader {
        char *&p;
        char *end;
        ull operator()() {
            while (p < end && (*p < '0' || *p > '9')) ++p;
            ull x = 0;
            while (p < end && *p >= '0' && *p <= '9') {
                x = x * 10 + (ull)(*p - '0');
                ++p;
            }
            return x;
        }
    };
    Reader rd = {p, end};

    int n = (int)rd();
    int m = (int)rd();
    ull a1 = rd();
    ull a2 = rd();

    // 生成字典：s[i][j] = (myRand(a1,a2) >> 32) & 1，j 为 01 串位置
    for (int i = 0; i < n; i++) {
        ull w0 = 0, w1 = 0, w2 = 0, w3 = 0;
        // 无分支写法：位值随机，if 会造成 50% 不可预测分支
        for (int j = 0; j < 64; j++) w0 |= ((myRand(a1, a2) >> 32) & 1) << j;
        for (int j = 0; j < 64; j++) w1 |= ((myRand(a1, a2) >> 32) & 1) << j;
        for (int j = 0; j < 64; j++) w2 |= ((myRand(a1, a2) >> 32) & 1) << j;
        for (int j = 0; j < 64; j++) w3 |= ((myRand(a1, a2) >> 32) & 1) << j;
        W[i][0] = w0;
        W[i][1] = w1;
        W[i][2] = w2;
        W[i][3] = w3;
    }

    // 16 块，每块按 16 bit 块值做计数排序
    for (int b = 0; b < 16; b++) {
        int wi = b >> 2;
        int sh = 16 * (b & 3);
        memset(cbuf, 0, sizeof(cbuf));
        for (int i = 0; i < n; i++) cbuf[(int)((W[i][wi] >> sh) & 0xFFFF)]++;
        int s = 0;
        for (int v = 0; v < 65536; v++) {
            head[b][v] = s;
            cur[v] = s;
            s += cbuf[v];
        }
        head[b][65536] = s;
        for (int i = 0; i < n; i++)
            ids[b][cur[(int)((W[i][wi] >> sh) & 0xFFFF)]++] = i;
    }

    // 4 bit 位序反转：01 串位置 4q+t 对应字节内的第 t 位（t=0 为最高位）
    static const int rev[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};

    int lastans = 0;
    char *o = outbuf;
    for (int qi = 0; qi < m; qi++) {
        while (p < end && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) ++p;
        ull q0 = 0, q1 = 0, q2 = 0, q3 = 0;
        for (int c = 0; c < 16; c++) q0 |= (ull)rev[hexv(*p++)] << (4 * c);
        for (int c = 0; c < 16; c++) q1 |= (ull)rev[hexv(*p++)] << (4 * c);
        for (int c = 0; c < 16; c++) q2 |= (ull)rev[hexv(*p++)] << (4 * c);
        for (int c = 0; c < 16; c++) q3 |= (ull)rev[hexv(*p++)] << (4 * c);
        int k = (int)rd();

        if (lastans) {
            q0 ^= ~0ull;
            q1 ^= ~0ull;
            q2 ^= ~0ull;
            q3 ^= ~0ull;
        }

        ull q[4] = {q0, q1, q2, q3};
        int ans = 0;
        for (int b = 0; b < 16 && !ans; b++) {
            int wi = b >> 2;
            int sh = 16 * (b & 3);
            int key = (int)((q[wi] >> sh) & 0xFFFF);
            int st = head[b][key], en = head[b][key + 1];
            for (int t = st; t < en; t++) {
                int id = ids[b][t];
                int d = __builtin_popcountll(W[id][0] ^ q0) +
                        __builtin_popcountll(W[id][1] ^ q1) +
                        __builtin_popcountll(W[id][2] ^ q2) +
                        __builtin_popcountll(W[id][3] ^ q3);
                if (d <= k) {
                    ans = 1;
                    break;
                }
            }
        }
        lastans = ans;
        *o++ = (char)('0' + ans);
        *o++ = '\n';
    }
    fwrite(outbuf, 1, (size_t)(o - outbuf), stdout);
    return 0;
}
