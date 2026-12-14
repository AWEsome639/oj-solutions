#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    // Read the two coin denominations.
    if (!(cin >> a >> b)) return 0;

    // Chicken McNugget theorem: for coprime a and b,
    // the largest amount that cannot be paid exactly is a*b - a - b.
    long long ans = a * b - a - b;

    cout << ans << endl;
    return 0;
}
