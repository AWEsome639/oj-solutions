#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    static char buf[500005];
    if (scanf("%s", buf) != 1) return 0;
    string S(buf);
    long long offset = 0;
    for (int i = 0; i < Q; ++i) {
        int t, x;
        scanf("%d %d", &t, &x);
        if (t == 1) offset = (offset + x) % N;
        else {
            long long idx = ((long long)(x - 1) - offset) % N;
            if (idx < 0) idx += N;
            putchar(S[(size_t)idx]);
            putchar('\n');
        }
    }
    return 0;
}
