#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int n;
long long xs[MAXN];
int ys[MAXN];
int dp[MAXN];
int bit[MAXN];
int ysize;
vector<int> touched;

// prefix maximum query on compressed y
int queryBIT(int i) {
    int res = 0;
    while (i > 0) {
        res = max(res, bit[i]);
        i -= i & (-i);
    }
    return res;
}

// point update with maximum
void updateBIT(int i, int val) {
    while (i <= ysize) {
        if (bit[i] < val) {
            if (bit[i] == 0) touched.push_back(i);
            bit[i] = val;
        }
        i += i & (-i);
    }
}

// cdq divide and conquer on original index order
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);

    vector<int> leftPart, rightPart;
    leftPart.reserve(mid - l + 1);
    rightPart.reserve(r - mid);
    for (int i = l; i <= mid; ++i) leftPart.push_back(i);
    for (int i = mid + 1; i <= r; ++i) rightPart.push_back(i);

    sort(leftPart.begin(), leftPart.end(), [](int a, int b) {
        return xs[a] < xs[b];
    });
    sort(rightPart.begin(), rightPart.end(), [](int a, int b) {
        return xs[a] < xs[b];
    });

    touched.clear();
    size_t p = 0;
    for (size_t q = 0; q < rightPart.size(); ++q) {
        int id = rightPart[q];
        // strict x: only insert left points with smaller x
        while (p < leftPart.size() && xs[leftPart[p]] < xs[id]) {
            updateBIT(ys[leftPart[p]], dp[leftPart[p]]);
            ++p;
        }
        // strict y: query prefix y - 1
        int best = queryBIT(ys[id] - 1);
        if (best + 1 > dp[id]) dp[id] = best + 1;
    }

    for (size_t i = 0; i < touched.size(); ++i) bit[touched[i]] = 0;

    cdq(mid + 1, r);
}

int main() {
    scanf("%d", &n);

    vector<long long> allY;
    allY.reserve(n);
    for (int i = 0; i < n; ++i) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        xs[i] = x;
        ys[i] = (int)y;
        allY.push_back(y);
    }

    sort(allY.begin(), allY.end());
    allY.erase(unique(allY.begin(), allY.end()), allY.end());
    ysize = (int)allY.size();

    for (int i = 0; i < n; ++i) {
        ys[i] = (int)(lower_bound(allY.begin(), allY.end(), (long long)ys[i]) - allY.begin()) + 1;
        dp[i] = 1;
    }

    cdq(0, n - 1);

    int ans = 1;
    for (int i = 0; i < n; ++i) ans = max(ans, dp[i]);
    printf("%d\n", ans);

    return 0;
}
