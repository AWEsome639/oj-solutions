#include <bits/stdc++.h>
using namespace std;

struct SegTreeMax {
    int size;
    vector<int> tree;

    SegTreeMax(int n = 0) {
        init(n);
    }

    void init(int n) {
        size = 1;
        while (size < n) size <<= 1;
        tree.assign(size << 1, -1);
    }

    void update(int pos, int val) {
        int p = pos + size;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = max(tree[p << 1], tree[(p << 1) | 1]);
        }
    }

    int query(int l, int r) const {
        if (l > r) return -1;
        l += size;
        r += size;
        int res = -1;
        while (l <= r) {
            if (l & 1) res = max(res, tree[l++]);
            if (!(r & 1)) res = max(res, tree[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

struct SegTreeMin {
    int size;
    vector<int> tree;

    SegTreeMin(int n = 0) {
        init(n);
    }

    void init(int n) {
        size = 1;
        while (size < n) size <<= 1;
        tree.assign(size << 1, INT_MAX);
    }

    void update(int pos, int val) {
        int p = pos + size;
        tree[p] = val;
        for (p >>= 1; p > 0; p >>= 1) {
            tree[p] = min(tree[p << 1], tree[(p << 1) | 1]);
        }
    }

    int query(int l, int r) const {
        if (l > r) return INT_MAX;
        l += size;
        r += size;
        int res = INT_MAX;
        while (l <= r) {
            if (l & 1) res = min(res, tree[l++]);
            if (!(r & 1)) res = min(res, tree[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<pair<long long, long long>> domino(N);
    for (int i = 0; i < N; ++i) {
        cin >> domino[i].first >> domino[i].second;
    }

    sort(domino.begin(), domino.end());

    vector<long long> pos(N), height(N);
    for (int i = 0; i < N; ++i) {
        pos[i] = domino[i].first;
        height[i] = domino[i].second;
    }

    vector<int> leftReach(N), rightReach(N);

    // rightReach[i] = rightmost index toppled if i is pushed to the right
    SegTreeMax segRight(N);
    for (int i = N - 1; i >= 0; --i) {
        int k = int(upper_bound(pos.begin(), pos.end(), pos[i] + height[i]) - pos.begin()) - 1;
        int best = i;
        if (k > i) {
            best = max(best, k);
            best = max(best, segRight.query(i + 1, k));
        }
        rightReach[i] = best;
        segRight.update(i, best);
    }

    // leftReach[i] = leftmost index toppled if i is pushed to the left
    SegTreeMin segLeft(N);
    for (int i = 0; i < N; ++i) {
        int k = int(lower_bound(pos.begin(), pos.end(), pos[i] - height[i]) - pos.begin());
        int best = i;
        if (k < i) {
            best = min(best, k);
            best = min(best, segLeft.query(k, i - 1));
        }
        leftReach[i] = best;
        segLeft.update(i, best);
    }

    // dp[k] = minimum pushes to knock down the first k dominoes
    vector<int> dp(N + 1, 0);

    // Active origins i whose rightReach[i] can still reach the current index.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> active;
    // Pair is (dp[i], rightReach[i]).

    for (int j = 0; j < N; ++j) {
        active.push(make_pair(dp[j], rightReach[j]));
        while (!active.empty() && active.top().second < j) {
            active.pop();
        }

        // Case 1: push j to the left.
        int best = dp[leftReach[j]];

        // Case 2: some i <= j is pushed to the right and covers j.
        if (!active.empty()) {
            best = min(best, active.top().first);
        }

        dp[j + 1] = best + 1;
    }

    cout << dp[N] << '\n';
    return 0;
}
