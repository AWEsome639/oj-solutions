#include <bits/stdc++.h>
using namespace std;

// Compare pow(A, C) and pow(B, C) without overflow
int main() {
    long long A, B, C;
    cin >> A >> B >> C;

    // If C is even, negative numbers become positive
    auto f = [&](long long x) -> long long {
        if (C % 2 == 0) return abs(x);
        else return x;
    };

    long long a = f(A), b = f(B);

    if (a < b) cout << "<" << endl;
    else if (a > b) cout << ">" << endl;
    else cout << "=" << endl;

    return 0;
}
