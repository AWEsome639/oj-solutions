#include <bits/stdc++.h>
using namespace std;

int main() {
    int d1, d2, d3;
    cin >> d1 >> d2 >> d3;
    int a = d1 + d2 + d3;
    int b = 2 * (d1 + d2);
    int c = 2 * (d1 + d3);
    int d = 2 * (d2 + d3);
    cout << min({a, b, c, d}) << endl;
    return 0;
}