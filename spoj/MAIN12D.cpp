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
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int N, M;
        cin >> N >> M;
        int max_d = 0;
        if (M > 0) {
            for (int i = 0; i < M; ++i) {
                int d;
                cin >> d;
                if (d > max_d) max_d = d;
            }
        }
        int A, B;
        if (M == 0) {
            A = N;
            B = N;
        } else {
            A = N - max_d;
            B = N;
        }
        if (A <= 0) {
            cout << "Case #" << case_num << ": 0/1\n";
        } else if (A == B) {
            cout << "Case #" << case_num << ": 1/1\n";
        } else {
            int g = gcd(A, B);
            cout << "Case #" << case_num << ": " << (A / g) << "/" << (B / g) << "\n";
        }
    }
    return 0;
}
