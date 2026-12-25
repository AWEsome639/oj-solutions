#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N, T;
    cin >> N >> T;
    int ans = INT_MAX;
    for (int i = 0; i < N; ++i) {
        int c, t;
        cin >> c >> t;
        // if time is within limit, update minimum cost
        if (t <= T) {
            ans = min(ans, c);
        }
    }
    // output result
    if (ans == INT_MAX) {
        cout << "TLE" << endl;
    } else {
        cout << ans << endl;
    }
    return 0;
}
