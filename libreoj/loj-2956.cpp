#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> bit;

void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

int kth(int k) {
    int pos = 0, sum = 0;
    for (int b = 1 << 20; b; b >>= 1) {
        if (pos + b <= n && sum + bit[pos + b] < k) {
            pos += b;
            sum += bit[pos];
        }
    }
    return pos + 1;
}

int main() {
    scanf("%d", &n);
    bit.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) add(i, 1);
    int cur = 0;
    for (int i = 0; i < n; i++) {
        int R;
        scanf("%d", &R);
        int sz = n - i;
        int rk = (cur + R) % sz;
        int p = kth(rk + 1);
        printf("%d\n", p);
        add(p, -1);
        cur = (rk == sz - 1) ? 0 : rk;
    }
    return 0;
}
// Time: O(N log N), Memory: O(N)
