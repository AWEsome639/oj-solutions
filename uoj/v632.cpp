// 验收器：把 uoj-632c.cpp / uoj-632b.cpp 当函数调用（fmemopen 换 stdin/stdout），与独立真值比对。
// 用法：g++ -O2 -std=c++14 -I shim -o v632 v632.cpp
#include <bits/stdc++.h>
using namespace std;

static string G_IN;
#define main sol_main
#ifdef SOL_B
#include "uoj-632b.cpp"
#define RESET_SOL() do { nodes.clear(); childs.clear(); ADJ.clear(); INBUF.clear(); } while (0)
#else
#include "uoj-632c.cpp"
#define RESET_SOL() do { NDS.clear(); ADJ.clear(); } while (0)
#endif
#undef main

static unsigned long long ADJ7[8];
static char OUTBUF[1 << 16];

static string runSol(const string& in) {
    RESET_SOL();
    FILE* im = fmemopen((void*)in.data(), in.size(), "r");
    FILE* om = fmemopen(OUTBUF, sizeof(OUTBUF), "w");
    FILE* os = stdin, *oo = stdout;
    stdin = im; stdout = om;
    sol_main();
    fflush(om);
    long olen = ftell(om);
    stdout = oo; stdin = os;
    fclose(im); fclose(om);
    return string(OUTBUF, olen > 0 ? (size_t)olen : 0);
}

// 独立真值：2^n 子集穷举判团
static void brute(int n, long long* cnt) {
    for (int S = 1; S < (1 << n); S++) {
        bool ok = true;
        int T = S;
        while (T && ok) {
            int i = __builtin_ctz(T); T &= T - 1;
            int T2 = T;
            while (T2) { int j = __builtin_ctz(T2); T2 &= T2 - 1; if (!((ADJ7[i] >> j) & 1)) { ok = false; break; } }
        }
        if (ok) cnt[__builtin_popcount(S)]++;
    }
}

static string buildInput(int n) {
    string s = to_string(n); s += '\n';
    for (int i = 0; i < n - 1; i++) {
        int L = (n - 1 - i + 3) / 4;
        for (int c = 0; c < L; c++) {
            int v = 0;
            for (int b = 0; b < 4; b++) {
                int j = i + 1 + 4 * c + b;
                if (j < n && ((ADJ7[i] >> j) & 1)) v |= 1 << b;
            }
            s += "0123456789abcdef"[v];
        }
        s += '\n';
    }
    return s;
}

// 无诱导 P4：4 点子图恰 3 条边且度序列 (1,1,2,2)
static bool isCograph(int n) {
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int c = b + 1; c < n; c++) for (int d = c + 1; d < n; d++) {
        int v[4] = {a, b, c, d}; int e = 0, dg[4] = {0, 0, 0, 0};
        for (int x = 0; x < 4; x++) for (int y = x + 1; y < 4; y++)
            if ((ADJ7[v[x]] >> v[y]) & 1) { e++; dg[x]++; dg[y]++; }
        if (e != 3) continue;
        int c1 = 0, c2 = 0;
        for (int x = 0; x < 4; x++) { if (dg[x] == 1) c1++; else if (dg[x] == 2) c2++; }
        if (c1 == 2 && c2 == 2) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    long long total = 0, fail = 0;
    for (int n = 1; n <= 7; n++) {
        long long cnt = 0;
        int pairs = n * (n - 1) / 2;
        unsigned long long lim = (n <= 1) ? 1ULL : (1ULL << pairs);
        for (unsigned long long e = 0; e < lim; e++) {
            memset(ADJ7, 0, sizeof(ADJ7));
            int idx = 0;
            for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++, idx++)
                if ((e >> idx) & 1) { ADJ7[i] |= 1ULL << j; ADJ7[j] |= 1ULL << i; }
            if (!isCograph(n)) continue;
            cnt++;
            long long want[9] = {0};
            brute(n, want);
            string in = buildInput(n);
            string got = runSol(in);
            string exp;
            for (int i = 1; i <= n; i++) { exp += to_string(want[i]); exp += (i == n ? '\n' : ' '); }
            if (got != exp) {
                if (fail < 3) printf("FAIL n=%d e=%llu\n got=%s exp=%s\n", n, e, got.c_str(), exp.c_str());
                fail++;
            }
            total++;
        }
        printf("n=%d cographs=%lld (known n=1..7: 1/2/8/52/472/5504/78416)\n", n, cnt);
        fflush(stdout);
    }
    printf("TOTAL=%lld FAIL=%lld\n", total, fail);
    return fail ? 1 : 0;
}
