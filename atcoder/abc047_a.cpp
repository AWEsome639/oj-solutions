#include <bits/stdc++.h>
using namespace std;

// Check if it's possible to split three packs into two groups with equal sum
int main() {
    int a, b, c;
    cin >> a >> b >> c;
    // Try all possible partitions into two groups
    // (a) vs (b+c)
    // (b) vs (a+c)
    // (c) vs (a+b)
    if (a == b + c || b == a + c || c == a + b) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
