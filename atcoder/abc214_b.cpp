#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int S, T;
    cin >> S >> T;
    int ans = 0;
    // Enumerate all possible values of a, b, c
    for (int a = 0; a <= S; ++a) {
        for (int b = 0; b <= S - a; ++b) {
            int max_c = S - a - b;
            for (int c = 0; c <= max_c; ++c) {
                if (a * b * c <= T) {
                    ++ans;
                }
            }
        }
    }
    cout << ans << endl;
    return 0;
}
