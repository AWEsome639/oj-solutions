#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N), C(N-1);
    for(int i = 0; i < N; ++i) cin >> A[i];
    for(int i = 0; i < N; ++i) cin >> B[i];
    for(int i = 0; i < N-1; ++i) cin >> C[i];

    int total = 0;
    // Add satisfaction for each dish eaten
    for(int i = 0; i < N; ++i) {
        total += B[A[i]-1];
    }
    // Add bonus satisfaction for consecutive dishes
    for(int i = 0; i < N-1; ++i) {
        if(A[i+1] == A[i]+1) {
            total += C[A[i]-1];
        }
    }
    cout << total << endl;
    return 0;
}
