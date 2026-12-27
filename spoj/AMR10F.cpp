#include <bits/stdc++.h>
using namespace std;

// AMR10F - Christmas Play
// For each test case, compute total cookies: N*A + D*N*(N-1)/2

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N, A, D;
        cin >> N >> A >> D;
        int total = N * A + D * N * (N - 1) / 2;
        cout << total << endl;
    }
    return 0;
}
