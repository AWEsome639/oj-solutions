#include <bits/stdc++.h>
using namespace std;

// Count the number of (X, Y, Z) with 0 <= X, Y, Z <= K and X + Y + Z == S
int main() {
    int K, S;
    cin >> K >> S;
    int ans = 0;
    // Enumerate X and Y, compute Z = S - X - Y
    for (int X = 0; X <= K; ++X) {
        for (int Y = 0; Y <= K; ++Y) {
            int Z = S - X - Y;
            if (0 <= Z && Z <= K) {
                ++ans;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
