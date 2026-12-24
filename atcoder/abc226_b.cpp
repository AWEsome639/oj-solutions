#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Use set to store unique sequences
    set<vector<int>> seqs;

    for (int i = 0; i < N; ++i) {
        int L;
        cin >> L;
        vector<int> seq(L);
        for (int j = 0; j < L; ++j) {
            cin >> seq[j];
        }
        seqs.insert(seq);
    }

    cout << seqs.size() << '\n';
    return 0;
}
