#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<pair<int,int>> ev;
        ev.reserve(2 * N);
        for (int i = 0; i < N; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            ev.push_back({a, 1});
            ev.push_back({b, -1});
        }
        sort(ev.begin(), ev.end(), [](const pair<int,int>&x, const pair<int,int>&y){
            if (x.first != y.first) return x.first < y.first;
            return x.second > y.second; // entry before exit if same time
        });
        int cur = 0, best = 0;
        for (auto &e : ev) {
            cur += e.second;
            if (cur > best) best = cur;
        }
        printf("%d\n", best);
    }
    return 0;
}
