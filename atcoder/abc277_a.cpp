#include <bits/stdc++.h>
using namespace std;

// Find the position of X in permutation P
int main() {
    int N, X;
    cin >> N >> X;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) {
        cin >> P[i];
    }
    for (int i = 0; i < N; ++i) {
        if (P[i] == X) {
            cout << (i + 1) << endl; // Output 1-based index
            break;
        }
    }
    return 0;
}
