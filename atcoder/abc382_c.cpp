#include <bits/stdc++.h>
using namespace std;

// ABC382 C: sushi j is eaten by the smallest index i with A_i <= B_j.
// Build pref[i]=min(A_0..A_i), which is non-increasing. pref[i] <= B iff
// some person among 0..i has A <= B, so the first i with pref[i] <= B equals
// the first person who accepts this sushi. Binary search that first i; if none
// print -1. O((N+M) log N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int j = 0; j < M; ++j) cin >> B[j];
    vector<int> pref(N);
    pref[0] = A[0];
    for (int i = 1; i < N; ++i) pref[i] = min(pref[i - 1], A[i]);
    for (int j = 0; j < M; ++j) {
        int b = B[j];
        int lo = 0, hi = N - 1, pos = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (pref[mid] <= b) {
                pos = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        cout << (pos == -1 ? -1 : pos + 1) << '\n';
    }
    return 0;
}
