#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // X: initial grams of sand, t: seconds passed
    long long X, t;
    cin >> X >> t;
    // sand left is max(X - t, 0LL)
    cout << max(X - t, 0LL) << endl;
    return 0;
}
