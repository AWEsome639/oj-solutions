#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    vector<pair<int, int>> queries(T);
    for (int i = 0; i < T; ++i) {
        int n;
        cin >> n;
        queries[i] = make_pair(n, i);
    }
    sort(queries.begin(), queries.end());

    vector<int> answer(T);
    size_t ptr = 0;

    while (ptr < queries.size() && queries[ptr].first <= 3) {
        int n = queries[ptr].first;
        answer[queries[ptr].second] = (n <= 1 ? 1 : 0);
        ++ptr;
    }

    long long v0 = 1, v1 = 1, v2 = 0, v3 = 0;

    for (int n = 4; ptr < queries.size(); ++n) {
        long long cur = (long long)(n + 1) * v3
                      - (long long)(n - 2) * v2
                      - (long long)(n - 5) * v1
                      + (long long)(n - 3) * v0;
        cur %= MOD;
        if (cur < 0) cur += MOD;

        v0 = v1;
        v1 = v2;
        v2 = v3;
        v3 = cur;

        while (ptr < queries.size() && queries[ptr].first == n) {
            answer[queries[ptr].second] = (int)cur;
            ++ptr;
        }
    }

    for (int i = 0; i < T; ++i) {
        cout << answer[i] << '\n';
    }
    return 0;
}
