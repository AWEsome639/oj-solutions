#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N, K;
    cin >> N >> K;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    vector<int> B(K);
    for (int i = 0; i < K; ++i) {
        cin >> B[i];
        --B[i]; // convert to 0-based index
    }

    // find the maximum tastiness
    int maxA = *max_element(A.begin(), A.end());

    // check if any disliked food has the maximum tastiness
    for (int i = 0; i < K; ++i) {
        if (A[B[i]] == maxA) {
            cout << "Yes" << endl;
            return 0;
        }
    }
    cout << "No" << endl;
    return 0;
}
