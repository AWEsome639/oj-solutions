#include <cstdio>
#include <vector>
using namespace std;

static char buf[1 << 22];
static int bufLen = 0, bufPos = 0;
static inline int rdInt() {
    if (bufPos == bufLen) { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; if (bufLen == 0) return -1; }
    while (bufPos < bufLen && (buf[bufPos] < '0' || buf[bufPos] > '9') && buf[bufPos] != '-') {
        bufPos++;
        if (bufPos == bufLen) { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; if (bufLen == 0) return -1; }
    }
    int sgn = 1;
    if (bufPos < bufLen && buf[bufPos] == '-') { sgn = -1; bufPos++; }
    int v = 0;
    while (bufPos < bufLen && buf[bufPos] >= '0' && buf[bufPos] <= '9') {
        v = v * 10 + (buf[bufPos] - '0');
        bufPos++;
        if (bufPos == bufLen) { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; if (bufLen == 0) break; }
    }
    return v * sgn;
}

static int L;
static int bit[5005];
static inline void bitAdd(int i, int d) { for (; i <= L + 1; i += i & (-i)) bit[i] += d; }
static inline int bitSum(int i) { int s = 0; for (; i > 0; i -= i & (-i)) s += bit[i]; return s; }

int main() {
    int N = rdInt();
    if (N < 0) return 0;
    int M = rdInt();
    L = rdInt();
    vector<vector<int> > addAt(L + 2), remAt(L + 2);
    vector<int> evY1, evY2;
    for (int i = 0; i < N; i++) {
        int x = rdInt(), y = rdInt(), X = rdInt(), Y = rdInt();
        evY1.push_back(y); evY2.push_back(Y);
        addAt[x].push_back(i);
        if (X + 1 <= L) remAt[X + 1].push_back(i);
    }
    vector<vector<int> > qAt(L + 2);
    vector<int> qx(M), qy(M);
    for (int i = 0; i < M; i++) {
        int x = rdInt(), y = rdInt();
        qx[i] = x; qy[i] = y;
        qAt[x].push_back(i);
    }
    vector<int> ans(M, 0);
    for (int x = 1; x <= L; x++) {
        for (size_t k = 0; k < addAt[x].size(); k++) {
            int e = addAt[x][k];
            bitAdd(evY1[e], 1);
            bitAdd(evY2[e] + 1, -1);
        }
        for (size_t k = 0; k < remAt[x].size(); k++) {
            int e = remAt[x][k];
            bitAdd(evY1[e], -1);
            bitAdd(evY2[e] + 1, 1);
        }
        for (size_t k = 0; k < qAt[x].size(); k++) {
            int q = qAt[x][k];
            ans[q] = bitSum(qy[q]);
        }
    }
    for (int i = 0; i < M; i++) printf("%d\n", ans[i]);
    return 0;
}
