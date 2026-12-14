#include <bits/stdc++.h>
using namespace std;

static long long ceil_div(long long a, long long b) {
    if (a >= 0) return (a + b - 1) / b;
    return a / b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<string> ps(N);
    int L = 0;
    for (int i = 0; i < N; i++) {
        cin >> ps[i];
        size_t dot = ps[i].find('.');
        if (dot != string::npos) L = max(L, (int)ps[i].size() - (int)dot - 1);
    }
    long long S = 1;
    for (int i = 0; i < L; i++) S *= 10;
    vector<long long> p(N);
    for (int i = 0; i < N; i++) {
        string z = ps[i];
        size_t dot = z.find('.');
        string intPart = dot == string::npos ? z : z.substr(0, dot);
        string frac = dot == string::npos ? "" : z.substr(dot + 1);
        while ((int)frac.size() < L) frac.push_back('0');
        long long val = 0;
        for (char c : intPart) if (isdigit(c)) val = val * 10 + (c - '0');
        for (char c : frac) val = val * 10 + (c - '0');
        p[i] = val;
    }
    long long twoS = 2 * S;
    for (long long K = 1; K <= 5000000; K++) {
        long long sumLo = 0, sumHi = 0;
        bool ok = true;
        for (int i = 0; i < N; i++) {
            long long lo = ceil_div(K * (2 * p[i] - 1), twoS);
            if (lo < 0) lo = 0;
            long long hi = ceil_div(K * (2 * p[i] + 1), twoS) - 1;
            if (hi < lo) { ok = false; break; }
            sumLo += lo;
            sumHi += hi;
        }
        if (ok && sumLo <= K && K <= sumHi) {
            cout << K << "\n";
            return 0;
        }
    }
    return 0;
}
// Time: O(N * Kmax), Memory: O(N)
