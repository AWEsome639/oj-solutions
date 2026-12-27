#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    int T;
    cin >> T;
    for (int k = 1; k <= T; ++k) {
        string s;
        cin >> s;
        size_t pos = s.find('/');
        int X = stoi(s.substr(0, pos));
        int Y = stoi(s.substr(pos + 1));
        int d = gcd(X, Y);
        X /= d;
        Y /= d;
        cout << "Case " << k << ": " << X << "/" << Y << endl;
    }
    return 0;
}
