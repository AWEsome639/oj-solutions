#include <bits/stdc++.h>
using namespace std;

int n;
int a[20];
int limitDepth;

// Number of misplaced adjacent boundaries plus a wrong bottom disk.
int heuristic() {
    int bad = 0;
    for (int i = 0; i + 1 < n; ++i) {
        if (abs(a[i] - a[i + 1]) != 1) {
            ++bad;
        }
    }
    if (a[n - 1] != n) {
        ++bad;
    }
    return bad;
}

bool dfs(int depth, int lastLen) {
    int h = heuristic();
    if (depth + h > limitDepth) {
        return false;
    }
    if (h == 0) {
        return true;
    }

    for (int len = 2; len <= n; ++len) {
        // Reversing the same prefix twice in a row undoes the previous move.
        if (len == lastLen) {
            continue;
        }

        reverse(a, a + len);
        if (dfs(depth + 1, len)) {
            return true;
        }
        reverse(a, a + len);
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n)) {
        return 0;
    }

    vector<int> raw(n);
    for (int i = 0; i < n; ++i) {
        cin >> raw[i];
    }

    // Compress the radii into ranks 1..n.
    vector<int> sorted = raw;
    sort(sorted.begin(), sorted.end());
    for (int i = 0; i < n; ++i) {
        a[i] = int(lower_bound(sorted.begin(), sorted.end(), raw[i]) - sorted.begin()) + 1;
    }

    for (limitDepth = heuristic(); ; ++limitDepth) {
        if (dfs(0, 0)) {
            cout << limitDepth << '\n';
            break;
        }
    }

    return 0;
}
