#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        for (int i = 0; i < N; ++i) {
            cin >> A[i];
        }
        int g = A[0];
        for (int i = 1; i < N; ++i) {
            g = gcd(g, A[i]);
        }
        if (g == 1) {
            cout << N << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
    return 0;
}
