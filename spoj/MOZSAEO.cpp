#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        int la = a.back() - '0';
        int lb = b.back() - '0';
        int sum = (la + lb) % 2;
        cout << (sum == 0 ? "even" : "odd") << '\n';
    }
    return 0;
}