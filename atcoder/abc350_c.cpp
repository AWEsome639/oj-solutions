#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N);
    for(int i=0; i<N; ++i) cin >> A[i];

    // pos[val] = index of value val+1 in A
    vector<int> pos(N);
    for(int i=0; i<N; ++i) pos[A[i]-1] = i;

    vector<pair<int,int>> ops;

    // For each position, if not correct, swap with the correct one
    for(int i=0; i<N; ++i) {
        if(A[i] != i+1) {
            int j = pos[i]; // position where i+1 is
            // Swap A[i] and A[j]
            ops.emplace_back(i+1, j+1); // 1-based output
            // Update pos array
            pos[A[i]-1] = j;
            pos[A[j]-1] = i;
            swap(A[i], A[j]);
        }
    }

    cout << ops.size() << '\n';
    for(auto &p : ops) {
        cout << p.first << ' ' << p.second << '\n';
    }
    return 0;
}
