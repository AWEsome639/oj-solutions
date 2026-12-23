#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<long long> A(N + 1);
    for (int i = 1; i <= N; ++i) scanf("%lld", &A[i]);
    string out;
    while (Q--) {
        int L, R;
        scanf("%d %d", &L, &R);
        if (L == R) out += to_string(A[L]);
        else out.push_back('0');
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
