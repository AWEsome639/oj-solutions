#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, Y;
    cin >> N >> Y;
    // Try all possible numbers of 10000-yen bills (x)
    for (int x = 0; x <= N; ++x) {
        // Try all possible numbers of 5000-yen bills (y)
        int rest = N - x;
        // For each x, y can be from 0 to rest
        // But we can solve for y directly:
        // Let z = N - x - y
        // 10000*x + 5000*y + 1000*z = Y
        // => 10000*x + 5000*y + 1000*(N-x-y) = Y
        // => 10000*x + 5000*y + 1000*N - 1000*x - 1000*y = Y
        // => (10000-1000)*x + (5000-1000)*y + 1000*N = Y
        // => 9000*x + 4000*y + 1000*N = Y
        // => 4000*y = Y - 9000*x - 1000*N
        int tmp = Y - 9000*x - 1000*N;
        if (tmp < 0) continue;
        if (tmp % 4000 != 0) continue;
        int y = tmp / 4000;
        int z = N - x - y;
        if (y < 0 || z < 0) continue;
        cout << x << " " << y << " " << z << endl;
        return 0;
    }
    // If no solution found
    cout << "-1 -1 -1" << endl;
    return 0;
}
