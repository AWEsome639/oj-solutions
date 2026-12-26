#include <bits/stdc++.h>
// Apple Market Problem
// Find minimal X such that #sellers with A_i <= X >= #buyers with B_i >= X

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<int> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < M; ++i) cin >> B[i];

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    // Binary search for minimal X
    int left = 1, right = 1000000001; // [left, right)
    while (left < right) {
        int mid = left + (right - left) / 2;

        // sellers: number of A_i <= mid
        int sellers = upper_bound(A.begin(), A.end(), mid) - A.begin();
        // buyers: number of B_i >= mid
        int buyers = B.end() - lower_bound(B.begin(), B.end(), mid);

        if (sellers >= buyers) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    cout << left << '\n';
    return 0;
}
