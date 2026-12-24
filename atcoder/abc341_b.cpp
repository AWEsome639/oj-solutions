#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i + 1 < N; ++i) {
        long long S, T;
        cin >> S >> T;
        long long times = A[i] / S;
        A[i] -= times * S;
        A[i + 1] += times * T;
    }
    cout << A[N - 1] << "\n";
    return 0;
}
