#include <bits/stdc++.h>
using namespace std;

int main() {
    int a1, a2, a3, b1, b2, b3, n;
    cin >> a1 >> a2 >> a3 >> b1 >> b2 >> b3 >> n;
    int cups = a1 + a2 + a3;
    int medals = b1 + b2 + b3;
    int shelves = (cups + 4) / 5 + (medals + 9) / 10;
    cout << (shelves <= n ? "YES" : "NO") << endl;
    return 0;
}