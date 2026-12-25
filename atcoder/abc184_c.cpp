#include <bits/stdc++.h>
using namespace std;

// Function to check if two positions are on the same diagonal
bool on_diagonal(long long r1, long long c1, long long r2, long long c2) {
    return (r1 + c1 == r2 + c2) || (r1 - c1 == r2 - c2);
}

// Function to check if two positions are within manhattan distance <= 3
bool within3(long long r1, long long c1, long long r2, long long c2) {
    return abs(r1 - r2) + abs(c1 - c2) <= 3;
}

int main() {
    // Read input
    long long r1, c1, r2, c2;
    cin >> r1 >> c1 >> r2 >> c2;

    // 0 moves: already at the target
    if (r1 == r2 && c1 == c2) {
        cout << 0 << endl;
        return 0;
    }

    // 1 move: same diagonal or within manhattan distance 3
    if (on_diagonal(r1, c1, r2, c2) || within3(r1, c1, r2, c2)) {
        cout << 1 << endl;
        return 0;
    }

    // 2 moves: 
    // - If the parity of (r1 + c1) and (r2 + c2) is the same, can always reach in 2 moves
    // - Or, if within manhattan distance 6
    // - Or, if can reach a point in 1 move that is on the same diagonal or within 3 of the target

    // Check parity
    if (((r1 + c1) & 1LL) == ((r2 + c2) & 1LL)) {
        cout << 2 << endl;
        return 0;
    }

    // Check manhattan distance <= 6
    if (abs(r1 - r2) + abs(c1 - c2) <= 6) {
        cout << 2 << endl;
        return 0;
    }

    // Try all positions within manhattan distance 3 from (r1, c1)
    for (int dr = -3; dr <= 3; ++dr) {
        for (int dc = -3; dc <= 3; ++dc) {
            if (abs(dr) + abs(dc) > 3) continue;
            long long nr = r1 + dr;
            long long nc = c1 + dc;
            if (on_diagonal(nr, nc, r2, c2) || within3(nr, nc, r2, c2)) {
                cout << 2 << endl;
                return 0;
            }
        }
    }

    // Try all positions on the same diagonal from (r1, c1)
    // (r1 + c1 == x + y) or (r1 - c1 == x - y)
    // For (r1 + c1 == x + y): y = (r1 + c1) - x
    // For (r1 - c1 == x - y): y = x - (r1 - c1)
    // Try x in [r2-3, r2+3]
    for (int d = -3; d <= 3; ++d) {
        long long x = r2 + d;
        long long y1 = (r1 + c1) - x;
        if (within3(x, y1, r2, c2)) {
            cout << 2 << endl;
            return 0;
        }
        long long y2 = x - (r1 - c1);
        if (within3(x, y2, r2, c2)) {
            cout << 2 << endl;
            return 0;
        }
    }

    // Otherwise, 3 moves are always enough
    cout << 3 << endl;
    return 0;
}
