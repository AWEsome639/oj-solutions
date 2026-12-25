#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> P(N + 1); // 1-based indexing for positions
    // pos_of[person number] = position in line (1-based)
    vector<int> pos_of(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> P[i];
        pos_of[P[i]] = i;
    }
    int Q;
    cin >> Q;
    while (Q--) {
        int A, B;
        cin >> A >> B;
        // Compare positions of person A and person B
        if (pos_of[A] < pos_of[B]) {
            cout << A << '\n';
        } else {
            cout << B << '\n';
        }
    }
    return 0;
}
