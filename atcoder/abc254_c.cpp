#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    vector<int> A(N);
    for (int &x : A) cin >> x;

    // Copy and sort A to get the target sorted array
    vector<int> B = A;
    sort(B.begin(), B.end());

    // For each residue class modulo K, collect elements
    vector<vector<int>> groupsA(K), groupsB(K);
    for (int i = 0; i < N; ++i) {
        groupsA[i % K].push_back(A[i]);
        groupsB[i % K].push_back(B[i]);
    }

    // For each group, sort and compare
    bool ok = true;
    for (int r = 0; r < K; ++r) {
        sort(groupsA[r].begin(), groupsA[r].end());
        sort(groupsB[r].begin(), groupsB[r].end());
        if (groupsA[r] != groupsB[r]) {
            ok = false;
            break;
        }
    }

    cout << (ok ? "Yes" : "No") << '\n';
    return 0;
}
