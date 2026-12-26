#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> X(M);
    for (int i = 0; i < M; ++i) {
        cin >> X[i];
        --X[i];
    }
    // Bridge e connects e and (e+1)%N. For a pair a->b, clockwise arc has
    // length d=(b-a+N)%N. Closing an edge on that arc forces length N-d
    // instead of d, i.e. adds delta = N-2d to the total; closing any other
    // edge keeps length d.
    vector<long long> diff(N + 1, 0);
    long long base = 0;
    for (int k = 0; k + 1 < M; ++k) {
        int a = X[k], b = X[k + 1];
        int d = (b - a + N) % N;
        base += d;
        long long delta = (long long)N - 2LL * d;
        int l = a, r = a + d;
        if (r <= N) {
            diff[l] += delta;
            diff[r] -= delta;
        } else {
            diff[l] += delta;
            diff[N] -= delta;
            diff[0] += delta;
            diff[r - N] -= delta;
        }
    }
    long long ans = LLONG_MAX, cur = 0;
    for (int e = 0; e < N; ++e) {
        cur += diff[e];
        ans = min(ans, base + cur);
    }
    cout << ans << '\n';
    return 0;
}
