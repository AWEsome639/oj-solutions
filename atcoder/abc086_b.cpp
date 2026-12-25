#include <bits/stdc++.h>
using namespace std;

// Check if n is a perfect square
bool is_square(long long n) {
    long long r = sqrt((long double)n);
    while ((r + 1) * (r + 1) <= n) ++r;
    while (r * r > n) --r;
    return r * r == n;
}

int main() {
    int a, b;
    cin >> a >> b;
    // Concatenate a and b as strings, then convert to integer
    string s = to_string(a) + to_string(b);
    long long num = stoll(s);
    if (is_square(num)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
