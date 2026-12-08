// LOJ #537 DNA 序列：统计长度为 k 的子串中出现次数最多的次数
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_map>
using namespace std;

static char inbuf[1 << 22];
static int inlen = 0, inpos = 0;
static inline int gc() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return inbuf[inpos++];
}
static void readStr(char *out) {
    int c;
    while ((c = gc()) <= 32 && c != -1) {}
    while (c > 32 && c != -1) { *out++ = (char)c; c = gc(); }
    *out = 0;
}
static long long readInt() {
    int c;
    while ((c = gc()) <= 32 && c != -1) {}
    long long v = 0;
    while (c > 32 && c != -1) { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

static char s[5000016];
static int cnt[1 << 20];

static inline int code(char ch) {
    if (ch == 'A') return 0;
    if (ch == 'C') return 1;
    if (ch == 'G') return 2;
    return 3;
}

int main() {
    readStr(s);
    long long kk = readInt();
    int n = (int)strlen(s);
    int k = (int)kk;
    if (k <= 0 || k > n) { printf("0\n"); return 0; }
    int ans = 0;
    if (k <= 10) {
        memset(cnt, 0, sizeof(int) * (size_t)(1 << (2 * k)));
        int v = 0;
        for (int i = 0; i < k; i++) v = v * 4 + code(s[i]);
        cnt[v]++;
        int mask = (1 << (2 * (k - 1)));
        for (int i = k; i < n; i++) {
            v = (v % mask) * 4 + code(s[i]);
            cnt[v]++;
        }
        for (int i = 0; i < (1 << (2 * k)); i++)
            if (cnt[i] > ans) ans = cnt[i];
    } else {
        unordered_map<unsigned long long, int> mp;
        mp.reserve((size_t)(n / 2 + 16));
        unsigned long long B = 1000003ULL, pw = 1;
        for (int i = 0; i < k - 1; i++) pw *= B;
        unsigned long long h = 0;
        for (int i = 0; i < k; i++) h = h * B + (unsigned long long)code(s[i]);
        ans = ++mp[h];
        for (int i = k; i < n; i++) {
            h = (h - (unsigned long long)code(s[i - k]) * pw) * B + (unsigned long long)code(s[i]);
            int c = ++mp[h];
            if (c > ans) ans = c;
        }
    }
    printf("%d\n", ans);
    return 0;
}
