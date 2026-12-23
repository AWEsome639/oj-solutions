#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char buf[BUFSIZE];
static int bufPos = 0, bufLen = 0;
inline int nextChar() {
    if (bufPos >= bufLen) {
        bufLen = (int)fread(buf, 1, BUFSIZE, stdin);
        bufPos = 0;
        if (bufLen == 0) return -1;
    }
    return buf[bufPos++];
}
inline long long nextLong() {
    int c = nextChar();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = nextChar();
    bool neg = false;
    if (c == '-') { neg = true; c = nextChar(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = nextChar(); }
    return neg ? -x : x;
}

int main() {
    int n = (int)nextLong();
    vector<long long> x(n);
    vector<int> dq(n);
    int head = 0, tail = 0, left = 0, ans = 0;
    for (int i = 0; i < n; ++i) {
        long long xi = nextLong();
        long long yi = nextLong();
        x[i] = xi;
        while (head < tail && x[dq[head]] > yi) {
            left = max(left, dq[head] + 1);
            ++head;
        }
        while (head < tail && x[dq[tail - 1]] <= xi) --tail;
        dq[tail++] = i;
        int cur = i - left + 1;
        if (cur > ans) ans = cur;
    }
    printf("%d\n", ans);
    return 0;
}
