#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int N, M;
    cin >> N >> M;
    vector<int> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < M; ++i) cin >> B[i];

    // Use multiset to store available noodles
    multiset<int> noodles;
    for (int i = 0; i < N; ++i) {
        noodles.insert(A[i]);
    }

    // For each day, try to find and remove a noodle of required length
    bool possible = true;
    for (int i = 0; i < M; ++i) {
        auto it = noodles.find(B[i]);
        if (it == noodles.end()) {
            possible = false;
            break;
        }
        noodles.erase(it);
    }

    // Output result
    cout << (possible ? "Yes" : "No") << endl;
    return 0;
}
