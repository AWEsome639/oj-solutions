#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int M = 10000000;
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        p[i] = x % M;
    }

    // f(0) = sum min(p, M-p)
    long long f0 = 0;
    for (int i = 0; i < N; ++i) {
        int d = p[i];
        if (d > M - d) d = M - d;
        f0 += d;
    }

    // delta(0) = sum over p: ((M-p)%M < M/2 ? +1 : -1)
    int delta0 = 0;
    for (int i = 0; i < N; ++i) {
        int x = (M - p[i]) % M;
        if (x < M / 2) delta0 += 1;
        else delta0 -= 1;
    }

    // events array: at position pos, add val to delta
    vector<int> events(M, 0);
    for (int i = 0; i < N; ++i) {
        int pos1 = p[i];
        int pos2 = (p[i] + M / 2) % M;
        events[pos1] += 2;      // -1 -> +1
        events[pos2] -= 2;      // +1 -> -1
    }

    long long best = f0;
    long long cur = f0;
    int delta = delta0;

    // sweep T = 0..M-1, but we already have f(0)
    // for T from 0 to M-2, update to f(T+1)
    for (int T = 0; T < M - 1; ++T) {
        cur += delta;
        if (cur < best) best = cur;
        delta += events[T + 1];
    }

    cout << best << "\n";
    return 0;
}
