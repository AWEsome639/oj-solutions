#include <cstdio>
#include <cstdint>
#include <cstring>
using namespace std;

static const int MAXC = 1000*1000+5;
static uint16_t bestVal[8*MAXC];   // packed: stamp(5 bits) << 11 | dist(11 bits)
static uint32_t distVal[MAXC];     // packed: stamp << 11 | dist
static int16_t g[MAXC];            // 0 free, 1 blocked
static int que[MAXC];

static char buf[1<<22];
static int bufLen = 0, bufPos = 0;
static inline int rd() {
    while (bufPos < bufLen && (buf[bufPos] < '0' || buf[bufPos] > '9') && buf[bufPos] != '-') bufPos++;
    if (bufPos >= bufLen) return -1;
    int sgn = 1;
    if (buf[bufPos] == '-') { sgn = -1; bufPos++; }
    int v = 0;
    while (bufPos < bufLen && buf[bufPos] >= '0' && buf[bufPos] <= '9') { v = v*10 + (buf[bufPos]-'0'); bufPos++; }
    return v*sgn;
}
static inline void refill() { bufLen = (int)fread(buf, 1, sizeof(buf), stdin); bufPos = 0; }
static inline int readTokenChar() {
    while (bufPos < bufLen) {
        char c = buf[bufPos];
        if (c=='.'||c=='X'||c=='S'||c=='F') { bufPos++; return c; }
        bufPos++;
    }
    refill();
    while (bufPos < bufLen) {
        char c = buf[bufPos];
        if (c=='.'||c=='X'||c=='S'||c=='F') { bufPos++; return c; }
        bufPos++;
    }
    return '.';
}

int main() {
    refill();
    int t = rd();
    if (t <= 0) return 0;
    int stamp = 0;
    const int dr[8]={-1,-1,0,1,1,1,0,-1};
    const int dc[8]={0,1,1,1,0,-1,-1,-1};
    for (int tc = 0; tc < t; tc++) {
        int n = rd(), m = rd();
        if (n <= 0) break;
        stamp++;
        int sr=-1, sc=-1, fr=-1, fc=-1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                char c = readTokenChar();
                int id = i*m + j;
                g[id] = (c=='X') ? 1 : 0;
                if (c=='S') { sr=i; sc=j; }
                if (c=='F') { fr=i; fc=j; }
            }
        }
        int head = 0, tail = 0;
        int s = sr*m + sc, target = fr*m + fc;
        distVal[s] = (uint32_t)((stamp<<11) | 0);
        que[tail++] = s;
        int ans = -1;
        uint16_t packedStamp = (uint16_t)(stamp << 11);
        while (head < tail) {
            int u = que[head++];
            uint32_t du = distVal[u];
            int d0 = (int)(du & 2047u);
            if (u == target) { ans = d0; break; }
            int r = u/m, c = u%m;
            int nd = d0 + 1;
            uint16_t pack = (uint16_t)(packedStamp | (uint16_t)nd);
            uint16_t stampOnly = packedStamp;
            for (int d = 0; d < 8; d++) {
                int rr = r + dr[d], cc = c + dc[d];
                int base = d*1010000; // direction base (size >= MAXC)
                while (rr >= 0 && rr < n && cc >= 0 && cc < m) {
                    int v = rr*m + cc;
                    if (g[v]) break;
                    uint16_t &bv = bestVal[base + v];
                    if ((bv & 0xF800) == stampOnly && (bv & 2047) <= nd) break;
                    bv = pack;
                    uint32_t &dv = distVal[v];
                    if ((dv >> 11) != (uint32_t)stamp) {
                        *(&dv) = (uint32_t)((stamp<<11) | nd);
                        que[tail++] = v;
                        if (v == target) { head = tail; ans = nd; break; }
                    }
                    rr += dr[d]; cc += dc[d];
                }
                if (ans >= 0) break;
            }
            if (ans >= 0) break;
        }
        printf("%d\n", ans);
    }
    return 0;
}
