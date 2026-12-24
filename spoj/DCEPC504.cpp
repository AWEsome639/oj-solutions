#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        unsigned long long K;
        scanf("%d %llu", &N, &K);
        int parity = __builtin_popcountll(K - 1) & 1;
        out += (parity == 0 ? "Male\n" : "Female\n");
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
