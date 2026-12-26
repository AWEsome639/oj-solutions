#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll M;
    cin >> N >> M;
    vector<ll> A(N);
    ll total = 0;
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        total += A[i];
    }
    sort(A.begin(), A.end());

    vector<pair<ll, ll>> grp;
    for (int i = 0; i < N; ) {
        int j = i;
        while (j < N && A[j] == A[i]) j++;
        grp.push_back({A[i], A[i] * (ll)(j - i)});
        i = j;
    }

    int K = (int)grp.size();
    struct Run { ll s, e, sum; };
    vector<Run> runs;
    ll maxRun = 0;

    for (int i = 0; i < K; ) {
        int j = i;
        ll s = grp[i].first;
        ll e = grp[i].first;
        ll sum = grp[i].second;
        while (j + 1 < K && grp[j + 1].first == grp[j].first + 1) {
            j++;
            e = grp[j].first;
            sum += grp[j].second;
        }
        runs.push_back({s, e, sum});
        maxRun = max(maxRun, sum);
        i = j + 1;
    }

    if (runs.size() >= 2 && runs.front().s == 0 && runs.back().e == M - 1) {
        maxRun = max(maxRun, runs.front().sum + runs.back().sum);
    }

    cout << total - maxRun << "\n";
    return 0;
}
