#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        long long p;
        scanf("%lld", &p);
        pref[i] = pref[i - 1] + p;
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    string out;
    while (Q--) {
        int A, B;
        scanf("%d %d", &A, &B);
        out += to_string(pref[B] - pref[A - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
