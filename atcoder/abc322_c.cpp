#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> A(M);
    for (int i = 0; i < M; ++i) {
        cin >> A[i];
    }

    int idx = 0; // Pointer to current firework day
    for (int i = 1; i <= N; ++i) {
        // Move idx to the first firework day >= i
        while (idx < M && A[idx] < i) ++idx;
        // A[idx] is the first firework day >= i
        cout << (A[idx] - i) << '\n';
    }

    return 0;
}
