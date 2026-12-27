#include <bits/stdc++.h>
using namespace std;

// Check if n is a perfect square, return sqrt(n) if yes, else -1
int isPerfectSquare(int n) {
    int s = int(sqrt(n) + 0.5); // round to nearest int
    if (s * s == n) return s;
    return -1;
}

int main() {
    int N;
    cin >> N;
    while (N--) {
        int A, B;
        cin >> A >> B;
        int sum = A * A + B * B;
        int C = isPerfectSquare(sum);
        if (C != -1) {
            cout << "YES " << C << endl;
        } else {
            cout << "NO" << endl;
        }
    }
    return 0;
}
