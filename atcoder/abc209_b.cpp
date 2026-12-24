#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, X;
    cin >> N >> X;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    int total = 0;
    for (int i = 0; i < N; ++i) {
        // Even-indexed products (1-based: 2nd, 4th, ...) get 1 yen discount
        if ((i + 1) % 2 == 0) {
            total += A[i] - 1;
        } else {
            total += A[i];
        }
    }
    if (total <= X) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
