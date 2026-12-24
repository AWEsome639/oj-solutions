#include <bits/stdc++.h>
using namespace std;
static inline long long readLL() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    bool neg = false;
    if (c == '-') { neg = true; c = getchar(); }
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    if (!neg) return (long long)x;
    if (x == 0) return 0;
    return -(long long)(x - 1) - 1;
}
int main() {
    int T = (int)readLL();
    string out;
    out.reserve((size_t)T * 4);
    for (int i = 0; i < T; ++i) {
        long long x = readLL();
        unsigned long long res = ((unsigned long long)x) >> 1;
        out += to_string(res);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
