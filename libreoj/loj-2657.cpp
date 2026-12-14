#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> bit;

void add(int i, int v) {
    for (; i <= 2 * n; i += i & -i) bit[i] += v;
}
int sum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    scanf("%d", &n);
    int N = 2 * n;
    vector<int> a(N + 1);
    bit.assign(N + 2, 0);
    for (int i = 1; i <= N; i++) {
        scanf("%d", &a[i]);
        add(i, 1);
    }
    vector<int> first(n + 1, 0);
    vector<int> swaps;
    for (int i = 1; i <= N; i++) {
        int x = a[i];
        if (first[x] == 0) {
            first[x] = i;
        } else {
            int j = first[x];
            int rj = sum(j);
            int ri = sum(i);
            for (int t = ri - 1; t >= rj + 1; t--) swaps.push_back(t);
            add(j, -1);
            add(i, -1);
            first[x] = 0;
        }
    }
    printf("%d\n", (int)swaps.size());
    for (size_t k = 0; k < swaps.size(); k++) printf("%d\n", swaps[k]);
    return 0;
}
// Time: O(n log n), Memory: O(n)
