#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> R(T);
    for (int i = 0; i < T; ++i) scanf("%d", &R[i]);
    vector<unsigned char> good(T + 1, 0);
    good[T] = 1;
    for (int p = T - 1; p >= 0; --p) {
        long long nxt = (long long)p + 1 + R[p];
        good[p] = (nxt <= T && good[(int)nxt]) ? 1 : 0;
    }
    string out;
    bool first = true;
    for (int k = 1; k <= T; ++k) {
        if (good[k]) {
            if (!first) out.push_back(' ');
            out += to_string(k);
            first = false;
        }
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
