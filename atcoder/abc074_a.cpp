#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, A;
    cin >> N >> A;
    // Total squares = N * N
    // Black squares = total - white = N*N - A
    cout << (N * N - A) << endl;
    return 0;
}
