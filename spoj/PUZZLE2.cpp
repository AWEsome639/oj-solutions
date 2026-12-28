#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
struct Col { ull lo, hi; bool operator<(const Col& o) const { return lo != o.lo ? lo < o.lo : hi < o.hi; } bool operator==(const Col& o) const { return lo == o.lo && hi == o.hi; } };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K;
    if (!(cin >> K)) return 0;
    while (K--) {
        int N, M;
        cin >> N >> M;
        vector<Col> A(M), B(M);
        for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
            string s; cin >> s;
            if (s == "BLUE") { if (i < 64) A[j].lo |= 1ULL << i; else A[j].hi |= 1ULL << (i - 64); }
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
            string s; cin >> s;
            if (s == "BLUE") { if (i < 64) B[j].lo |= 1ULL << i; else B[j].hi |= 1ULL << (i - 64); }
        }
        vector<Col> sortedB = B;
        sort(sortedB.begin(), sortedB.end());
        bool possible = false;
        for (int d = 0; d < M && !possible; d++) {
            ull rlo = A[0].lo ^ B[d].lo, rhi = A[0].hi ^ B[d].hi;
            vector<Col> tmp(M);
            for (int j = 0; j < M; j++) tmp[j] = {A[j].lo ^ rlo, A[j].hi ^ rhi};
            sort(tmp.begin(), tmp.end());
            if (tmp == sortedB) possible = true;
        }
        cout << (possible ? "YES" : "NO") << '\n';
    }
    return 0;
}
