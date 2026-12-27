#include <bits/stdc++.h>
using namespace std;

// Simulate a throw starting at position i with distance d on the given map.
// Returns a tuple: (number of skips, length, initial position i, -d)
tuple<int, int, int, int> simulate(const string& s, int i, int d) {
    int n = s.size();
    int count = 0;
    int last = i;
    int p = i;
    if (s[p] != '.') {
        // First landing is obstacle
        return make_tuple(0, i, i, -d);
    }
    while (p < n) {
        if (s[p] == '.') {
            count++;
            last = p;
            p += d;
        } else {
            last = p;
            break;
        }
    }
    // If p >= n after water, last is last water or obstacle
    return make_tuple(count, last, i, -d);
}

int main() {
    string line;
    while (getline(cin, line)) {
        // Remove trailing \r if present (for Windows line endings)
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "END") break;
        int n = line.size();
        tuple<int, int, int, int> best = make_tuple(-1, -1, -1, 0);
        int best_i = 0, best_d = 1;
        for (int i = 0; i < n; ++i) {
            for (int d = 1; d <= n; ++d) {
                auto res = simulate(line, i, d);
                if (res > best) {
                    best = res;
                    best_i = i;
                    best_d = d;
                }
            }
        }
        cout << best_i << " " << best_d << endl;
    }
    return 0;
}
