#include <bits/stdc++.h>
using namespace std;

// ABC240 A: points 1..10 are arranged around a circle in numeric order and
// consecutive points (including 1 and 10) are directly connected.
int main() {
    int a, b;
    cin >> a >> b; // 1 <= a < b <= 10
    cout << ((b - a == 1 || (a == 1 && b == 10)) ? "Yes\n" : "No\n");
    return 0;
}
