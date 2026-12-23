#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 20;
static char inbuf[BUFSIZE], outbuf[BUFSIZE];
static int inPos = 0, inLen = 0, outPos = 0;
inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inbuf, 1, BUFSIZE, stdin);
        inPos = 0;
        if (inLen == 0) return -1;
    }
    return inbuf[inPos++];
}
inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
inline void flushOut() { if (outPos) { fwrite(outbuf, 1, outPos, stdout); outPos = 0; } }
inline void writeInt(long long x) {
    char tmp[24]; int l = 0;
    if (x == 0) tmp[l++] = '0';
    else { while (x) { tmp[l++] = char('0' + x % 10); x /= 10; } }
    while (l) outbuf[outPos++] = tmp[--l];
    outbuf[outPos++] = '\n';
    if (outPos > BUFSIZE - 30) flushOut();
}
int main() {
    int T = readInt();
    if (T <= 0) return 0;
    while (T--) {
        long long H = readInt(), P = readInt(), A = readInt();
        int lo = 1, hi = 2000;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            long long damage = P * mid * (mid + 1) / 2 - A * (mid - 1);
            if (damage >= H) hi = mid;
            else lo = mid + 1;
        }
        writeInt(2LL * lo - 1);
    }
    flushOut();
    return 0;
}
