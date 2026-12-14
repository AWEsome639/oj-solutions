#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> bit;

void add(int i, int v) {
    for (; i <= 2 * n; i += i & -i) bit[i] += v;
}
int query(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    scanf("%d", &n);
    bit.assign(2 * n + 2, 0);
    vector<int> pos(n + 1, 0);
    long long swaps = 0;
    for (int i = 1; i <= 2 * n; i++) {
        int a;
        scanf("%d", &a);
        if (pos[a] == 0) {
            pos[a] = i;
            add(i, 1);
        } else {
            int j = pos[a];
            swaps += query(i - 1) - query(j);
            add(j, -1);
            pos[a] = 0;
        }
    }
    printf("%lld\n", (long long)n + swaps);
    return 0;
}
// Time: O(n log n), Memory: O(n)
