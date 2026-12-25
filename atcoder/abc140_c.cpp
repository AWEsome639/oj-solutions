#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> B(N-1);
    for(int i = 0; i < N-1; ++i) {
        cin >> B[i];
    }
    vector<int> A(N);
    // A[0] can be at most B[0]
    A[0] = B[0];
    // A[N-1] can be at most B[N-2]
    A[N-1] = B[N-2];
    // For 1 <= i <= N-2, A[i] can be at most min(B[i-1], B[i])
    for(int i = 1; i < N-1; ++i) {
        A[i] = min(B[i-1], B[i]);
    }
    // Calculate sum
    int sum = 0;
    for(int i = 0; i < N; ++i) {
        sum += A[i];
    }
    cout << sum << endl;
    return 0;
}
