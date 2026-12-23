#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        char buf[2005];
        scanf("%s", buf);
        string S = buf;
        string T;
        for (char c : S) {
            if (c >= 'a' && c <= 'z') {
                T.push_back(c);
            } else if (c >= '0' && c <= '9') {
                int k = c - '0';
                if (k == 0) {
                    T.clear();
                } else {
                    string old = T;
                    for (int r = 1; r < k; ++r) T += old;
                }
            }
        }
        int Q;
        scanf("%d", &Q);
        while (Q--) {
            long long X;
            scanf("%lld", &X);
            if (X < 1 || X > (long long)T.size()) out += "-1\n";
            else {
                out.push_back(T[(size_t)(X - 1)]);
                out.push_back('\n');
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
