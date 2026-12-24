#include <bits/stdc++.h>
using namespace std;

// Function f(x) = x^2 + 2x + 3
int f(int x) {
    return x * x + 2 * x + 3;
}

int main() {
    int t;
    cin >> t;
    int a = f(t);
    int b = f(a + t);
    int c = f(a);
    int ans = f(b + c);
    cout << ans << endl;
    return 0;
}
