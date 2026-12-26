#include <bits/stdc++.h>
using namespace std;

// ABC376 C: buy one box of size x, need a perfect matching where every box
// size >= assigned toy size. Sort toys a ascending and existing boxes b
// ascending. For a fixed x, merge b with the single new box x in sorted order
// and greedily match each box (ascending) to the smallest unmatched toy; a box
// too small for the smallest remaining toy is skipped. Feasibility is monotone
// in x, so binary search the minimum x in [1, 1e9]. If the largest tested x is
// infeasible, print -1. Each check is O(N).
static bool feasible(const vector<int>& a, const vector<int>& b, int x) {
    int N = (int)a.size();
    int i = 0, j = 0;
    bool xUsed = false;
    while (i < N) {
        int box;
        if (!xUsed && (j >= N - 1 || x <= b[j])) {
            box = x;
            xUsed = true;
        } else if (j < N - 1) {
            box = b[j++];
        } else {
            return false;
        }
        if (box >= a[i]) ++i;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> a(N), b(N - 1);
    for (int i = 0; i < N; ++i) cin >> a[i];
    for (int i = 0; i < N - 1; ++i) cin >> b[i];
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    if (!feasible(a, b, 1000000000)) {
        cout << -1 << '\n';
        return 0;
    }
    int lo = 1, hi = 1000000000;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(a, b, mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
