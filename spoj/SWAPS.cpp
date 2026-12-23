#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 50000;
int n, B, nb;
vector<int> a;
vector<vector<int>> blocks;
vector<int> bitVal;

void bitAdd(int x, int v) {
    for (; x <= MAXV; x += x & -x) bitVal[x] += v;
}
long long bitSum(int x) {
    long long s = 0;
    for (; x > 0; x -= x & -x) s += bitVal[x];
    return s;
}

// count values < v in index range [l, r]
inline long long queryLess(int l, int r, int v) {
    if (l > r) return 0;
    long long res = 0;
    while (l <= r && l % B != 0) {
        if (a[l] < v) ++res;
        ++l;
    }
    while (l + B - 1 <= r) {
        const vector<int> &vec = blocks[l / B];
        res += lower_bound(vec.begin(), vec.end(), v) - vec.begin();
        l += B;
    }
    while (l <= r) {
        if (a[l] < v) ++res;
        ++l;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> n)) return 0;
    a.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    bitVal.assign(MAXV + 2, 0);
    long long inv = 0;
    for (int i = 0; i < n; ++i) {
        inv += i - bitSum(a[i]);
        bitAdd(a[i], 1);
    }
    B = 700;
    nb = (n + B - 1) / B;
    blocks.assign(nb, {});
    for (int i = 0; i < n; ++i) blocks[i / B].push_back(a[i]);
    for (int b = 0; b < nb; ++b) sort(blocks[b].begin(), blocks[b].end());
    int M;
    cin >> M;
    while (M--) {
        int x, y;
        cin >> x >> y;
        --x;
        int old = a[x];
        if (old != y) {
            long long oldLG = x - queryLess(0, x - 1, old + 1);
            long long oldRL = queryLess(x + 1, n - 1, old);
            long long newLG = x - queryLess(0, x - 1, y + 1);
            long long newRL = queryLess(x + 1, n - 1, y);
            inv += (newLG + newRL) - (oldLG + oldRL);
            int b = x / B;
            auto &vec = blocks[b];
            auto it = lower_bound(vec.begin(), vec.end(), old);
            vec.erase(it);
            vec.insert(lower_bound(vec.begin(), vec.end(), y), y);
            a[x] = y;
        }
        cout << inv << '\n';
    }
    return 0;
}
