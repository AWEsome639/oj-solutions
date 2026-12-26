#include <bits/stdc++.h>
using namespace std;
static const int BUFSIZE = 1 << 16;
static char buf[BUFSIZE];

int main() {
    // read n, m first via buffered scanner
    int n = 0, m = 0;
    int idx = 0, len = 0;
    auto gc = [&]() -> char {
        if (idx >= len) { len = (int)fread(buf, 1, BUFSIZE, stdin); idx = 0; if (len == 0) return 0; }
        return buf[idx++];
    };
    char c = gc();
    while (c != 0 && (c < '0' || c > '9')) c = gc();
    while (c >= '0' && c <= '9') { n = n * 10 + (c - '0'); c = gc(); }
    while (c != 0 && (c < '0' || c > '9')) c = gc();
    while (c >= '0' && c <= '9') { m = m * 10 + (c - '0'); c = gc(); }
    int row = 1, col = 1;
    while (true) {
        if (c == 0) {
            if (idx >= len) { len = (int)fread(buf, 1, BUFSIZE, stdin); idx = 0; if (len == 0) break; }
            c = buf[idx++];
            continue;
        }
        if (c == '1') {
            int ans = max(max(row, col), max(n - row + 1, m - col + 1));
            printf("%d\n", ans);
            return 0;
        }
        if (c == '0') {
            col++;
            if (col > m) { col = 1; row++; }
        }
        if (idx >= len) { len = (int)fread(buf, 1, BUFSIZE, stdin); idx = 0; if (len == 0) break; }
        c = buf[idx++];
    }
    return 0;
}
