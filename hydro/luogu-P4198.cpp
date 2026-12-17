#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000 + 5;

int n, m;
long long heightOf[MAXN];
int maxIdx[MAXN * 4];
int visibleCnt[MAXN * 4];

// Returns true if slope(a) > slope(b).
// Index 0 represents slope 0.
bool greaterSlope(int a, int b) {
    if (a == 0) return false;
    if (b == 0) return heightOf[a] > 0;
    return heightOf[a] * (long long)b > heightOf[b] * (long long)a;
}

// Counts prefix maxima in node p that are strictly greater than slope(t).
int calc(int p, int l, int r, int t) {
    if (!greaterSlope(maxIdx[p], t)) return 0;
    if (l == r) return 1;

    int mid = (l + r) >> 1;
    int leftChild = p << 1;
    int rightChild = leftChild | 1;

    if (!greaterSlope(maxIdx[leftChild], t)) {
        return calc(rightChild, mid + 1, r, t);
    }

    return calc(leftChild, l, mid, t)
         + visibleCnt[p] - visibleCnt[leftChild];
}

void pull(int p, int l, int r) {
    int mid = (l + r) >> 1;
    int leftChild = p << 1;
    int rightChild = leftChild | 1;

    maxIdx[p] = greaterSlope(maxIdx[rightChild], maxIdx[leftChild])
              ? maxIdx[rightChild]
              : maxIdx[leftChild];

    visibleCnt[p] = visibleCnt[leftChild]
                  + calc(rightChild, mid + 1, r, maxIdx[leftChild]);
}

void update(int p, int l, int r, int pos, long long y) {
    if (l == r) {
        heightOf[pos] = y;
        maxIdx[p] = (y > 0 ? pos : 0);
        visibleCnt[p] = (y > 0 ? 1 : 0);
        return;
    }

    int mid = (l + r) >> 1;
    if (pos <= mid) {
        update(p << 1, l, mid, pos, y);
    } else {
        update(p << 1 | 1, mid + 1, r, pos, y);
    }

    pull(p, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    while (m--) {
        int x;
        long long y;
        cin >> x >> y;

        update(1, 1, n, x, y);
        cout << visibleCnt[1] << '\n';
    }

    return 0;
}
