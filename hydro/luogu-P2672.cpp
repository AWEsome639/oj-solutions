#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<long long> s(n + 1), a(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &s[i]);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);

    // inside: houses within current farthest distance, gain is a[i]
    // outside: houses beyond current farthest distance, key is a[i] + 2*s[i]
    priority_queue<pair<long long, int> > inside, outside;

    for (int i = 1; i <= n; ++i) {
        outside.push(make_pair(a[i] + 2LL * s[i], i));
    }

    vector<char> used(n + 1, 0);
    int ptr = 0;          // largest chosen index
    long long dist = 0;   // farthest chosen distance
    long long answer = 0;

    for (int x = 1; x <= n; ++x) {
        while (!outside.empty()) {
            pair<long long, int> cur = outside.top();
            if (used[cur.second] || cur.second <= ptr) outside.pop();
            else break;
        }
        while (!inside.empty() && used[inside.top().second]) inside.pop();

        long long gain_in = -1;
        long long gain_out = -1;
        if (!inside.empty()) gain_in = inside.top().first;
        if (!outside.empty()) gain_out = outside.top().first - 2LL * dist;

        if (gain_in >= gain_out) {
            pair<long long, int> cur = inside.top();
            inside.pop();
            answer += cur.first;
            used[cur.second] = 1;
        } else {
            pair<long long, int> cur = outside.top();
            outside.pop();
            int j = cur.second;
            answer += cur.first - 2LL * dist;

            for (int k = ptr + 1; k < j; ++k) {
                inside.push(make_pair(a[k], k));
            }

            ptr = j;
            dist = s[j];
            used[j] = 1;
        }

        printf("%lld\n", answer);
    }

    return 0;
}
