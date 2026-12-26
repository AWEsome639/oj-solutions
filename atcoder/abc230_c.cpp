#include <bits/stdc++.h>
using namespace std;

int main() {
    // Read input
    long long N, A, B, P, Q, R, S;
    cin >> N >> A >> B >> P >> Q >> R >> S;

    // Calculate the dimensions of the output grid
    long long height = Q - P + 1;
    long long width = S - R + 1;

    // Iterate over each cell in the output grid
    for (long long i = 0; i < height; ++i) {
        string row;
        for (long long j = 0; j < width; ++j) {
            // Calculate the actual grid coordinates
            long long x = P + i;
            long long y = R + j;

            // Check if the cell (x, y) is painted black
            bool is_black = false;

            // First operation: (A+k, B+k)
            if (x - A == y - B) {
                long long k = x - A;
                if (max(1 - A, 1 - B) <= k && k <= min(N - A, N - B)) {
                    is_black = true;
                }
            }

            // Second operation: (A+k, B-k)
            if (x - A == B - y) {
                long long k = x - A;
                if (max(1 - A, B - N) <= k && k <= min(N - A, B - 1)) {
                    is_black = true;
                }
            }

            // Append the result to the row
            row += (is_black ? '#' : '.');
        }
        // Print the row
        cout << row << '\n';
    }

    return 0;
}
