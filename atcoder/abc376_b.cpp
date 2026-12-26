#include <bits/stdc++.h>
using namespace std;

// Function to compute minimal distance on a ring of size N, avoiding forbidden position
int ring_dist(int from, int to, int forbidden, int N) {
    // If forbidden is not between from and to, just compute minimal distance
    // But we must not step on forbidden
    // Since forbidden != to (guaranteed), we can move as usual, just not step on forbidden
    // Try both directions (clockwise and counterclockwise)
    int res = INT_MAX;
    // Clockwise
    int cur = from;
    int steps = 0;
    while (cur != to) {
        cur = cur % N + 1;
        steps++;
        if (cur == forbidden) break;
    }
    if (cur == to) res = min(res, steps);
    // Counterclockwise
    cur = from;
    steps = 0;
    while (cur != to) {
        cur = (cur - 2 + N) % N + 1;
        steps++;
        if (cur == forbidden) break;
    }
    if (cur == to) res = min(res, steps);
    return res;
}

int main() {
    int N, Q;
    cin >> N >> Q;
    vector<pair<char, int>> instr(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> instr[i].first >> instr[i].second;
    }
    // Initial positions
    int l = 1, r = 2;
    int total = 0;
    for (int i = 0; i < Q; ++i) {
        char H = instr[i].first;
        int T = instr[i].second;
        if (H == 'L') {
            // Move left hand from l to T, right hand stays at r
            int d = ring_dist(l, T, r, N);
            total += d;
            l = T;
        } else {
            // Move right hand from r to T, left hand stays at l
            int d = ring_dist(r, T, l, N);
            total += d;
            r = T;
        }
    }
    cout << total << endl;
    return 0;
}
