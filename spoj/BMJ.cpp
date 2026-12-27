#include <bits/stdc++.h>
// Bee Maja - Willi numbers to Maja coordinates
// Directions: dx, dy as per problem statement
// Precompute up to MAXN, then answer queries

using namespace std;

const int MAXN = 100000 + 5; // max input < 100000

int x[MAXN+5], y[MAXN+5];

int main() {
    // Direction arrays: 0 to 5
    int dx[6] = {-1, -1, 0, 1, 1, 0};
    int dy[6] = {1, 0, -1, -1, 0, 1};

    // Initialize
    x[1] = 0; y[1] = 0;
    x[2] = 0; y[2] = 1;

    int cnt = 2; // current number
    int cir = 1; // current layer

    // Precompute all positions up to MAXN
    while (cnt < MAXN) {
        // (a) Move in direction 0 for cir-1 steps
        for (int i = 1; i < cir && cnt < MAXN; ++i) {
            ++cnt;
            x[cnt] = x[cnt-1] + dx[0];
            y[cnt] = y[cnt-1] + dy[0];
        }
        // (b) For directions 1 to 5 (except last), each for cir steps
        for (int j = 1; j < 5 && cnt < MAXN; ++j) {
            for (int i = 1; i <= cir && cnt < MAXN; ++i) {
                ++cnt;
                x[cnt] = x[cnt-1] + dx[j];
                y[cnt] = y[cnt-1] + dy[j];
            }
        }
        // (c) Last direction (5), for cir steps (i=0 to cir)
        for (int i = 0; i <= cir && cnt < MAXN; ++i) {
            ++cnt;
            x[cnt] = x[cnt-1] + dx[5];
            y[cnt] = y[cnt-1] + dy[5];
        }
        ++cir;
    }

    int n;
    while (cin >> n) {
        cout << x[n] << " " << y[n] << "\n";
    }
    return 0;
}
