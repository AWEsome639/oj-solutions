#include <bits/stdc++.h>
// Problem: Find all possible coordinates that could be black
// There are 2,000,001 stones at positions -1,000,000 to 1,000,000
// K consecutive stones are black, and stone at X is black
// Output all possible coordinates that could be black

using namespace std;

int main() {
    int K, X;
    cin >> K >> X;

    // The leftmost black segment can start at max(X - (K-1), -1e6)
    // The rightmost black segment can start at min(X, 1e6 - (K-1))
    int left = max(-1000000, X - (K - 1));
    int right = min(1000000 - K + 1, X);

    // The possible black coordinates are from left to right+K-1
    int ans_l = left;
    int ans_r = right + K - 1;
    ans_r = min(ans_r, 1000000);

    for (int i = ans_l; i <= ans_r; ++i) {
        if (i > ans_l) cout << ' ';
        cout << i;
    }
    cout << endl;
    return 0;
}
