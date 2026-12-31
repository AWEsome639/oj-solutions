#include <cstdio>
#include <vector>
using namespace std;

static char buf[1 << 22];
static int bufLen = 0, bufPos = 0;
static inline int nextInt() {
    for (;;) {
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) return -1;
        }
        if (buf[bufPos] > ' ') break;
        bufPos++;
    }
    int v = 0;
    for (;;) {
        if (bufPos >= bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) break;
        }
        char c = buf[bufPos];
        if (c < '0' || c > '9') { bufPos++; break; }
        v = v * 10 + (c - '0');
        bufPos++;
    }
    return v;
}

int main() {
    int N = nextInt();
    int K = nextInt();
    if (N < 0 || K < 0) return 0;
    vector<int> x((size_t)N + 1);
    for (int i = 1; i <= N; i++) x[i] = nextInt();
    vector<int> dq((size_t)N + 1);
    int head = 0, tail = 0; /* [head, tail) holds decreasing values */
    long long total = 0;
    for (int d = 1; d <= N; d++) {
        while (tail > head && x[dq[tail - 1]] <= x[d]) tail--;
        dq[tail++] = d;
        int lowest = d - K + 1;
        while (head < tail && dq[head] < lowest) head++;
        total += x[dq[head]];
    }
    printf("%lld\n", total);
    return 0;
}
