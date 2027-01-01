#include <bits/stdc++.h>
using namespace std;

// MWPZ017 - sorting a hand of cards by "take one card out, put it anywhere".
// Cards that never move must already appear in increasing order, and any
// increasing subsequence can be left in place while the rest are inserted one
// by one into their final slots, so the answer is N - (longest increasing
// subsequence length).

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> tail;
    while (T--) {
        int n;
        scanf("%d", &n);
        tail.clear();
        for (int i = 0; i < n; i++) {
            int x;
            scanf("%d", &x);
            vector<int>::iterator it = lower_bound(tail.begin(), tail.end(), x);
            if (it == tail.end()) tail.push_back(x);
            else *it = x;
        }
        printf("%d\n", n - (int)tail.size());
    }
    return 0;
}
