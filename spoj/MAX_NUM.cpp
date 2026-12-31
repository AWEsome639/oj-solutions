#include <cstdio>
#include <cstring>
static char buf[1 << 26];
static int blen = 0, bpos = 0;
static int gc() {
    if (bpos >= blen) { blen = (int)fread(buf, 1, sizeof(buf), stdin); bpos = 0; if (blen <= 0) return -1; }
    return buf[bpos++];
}
static char num[100005];
static char stk[100005];
int main() {
    int t = 0, c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    while (c >= '0' && c <= '9') { t = t * 10 + c - '0'; c = gc(); }
    for (int tc = 0; tc < t; ++tc) {
        while (c != -1 && c != '0' + 0 && (c < '0' || c > '9')) c = gc();
        int nlen = 0;
        while (c >= '0' && c <= '9') { num[nlen++] = (char)c; c = gc(); }
        while (c != -1 && (c < '0' || c > '9')) c = gc();
        long long k = 0;
        while (c >= '0' && c <= '9') { k = k * 10 + c - '0'; c = gc(); }
        if (k >= nlen) { printf("\n"); continue; }
        int top = 0;
        long long rem = k;
        for (int i = 0; i < nlen; ++i) {
            while (top > 0 && rem > 0 && stk[top - 1] < num[i]) { --top; --rem; }
            stk[top++] = num[i];
        }
        top -= (int)rem;
        stk[top] = 0;
        printf("%s\n", stk);
    }
    return 0;
}
