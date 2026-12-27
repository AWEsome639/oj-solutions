#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of all odd numbers <= x
// f(x) = m^2, where m = floor((x+1)/2)
long long f(long long x) {
    if (x < 0) return 0;
    long long m = (x + 1) / 2;
    return m * m;
}

int main() {
    long long a, b;
    cin >> a >> b;
    cout << f(b) - f(a - 1) << endl;
    return 0;
}
