#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, l, c, d, p, nl, np;
    cin >> n >> k >> l >> c >> d >> p >> nl >> np;
    int total_drink = (k * l) / nl;
    int total_lime = c * d;
    int total_salt = p / np;
    int total_toasts = min({total_drink, total_lime, total_salt}) / n;
    cout << total_toasts << endl;
    return 0;
}