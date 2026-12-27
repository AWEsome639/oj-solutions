#include <bits/stdc++.h>
// Mo's algorithm for range queries
using namespace std;
typedef long long ll;

// Compute gcd(a, b)
ll gcd(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

struct Query {
    int l, r, idx;
    bool operator<(const Query& other) const {
        static int block_size = 223; // sqrt(5e4) ~ 223
        int block_a = l / block_size, block_b = other.l / block_size;
        if (block_a != block_b) return block_a < block_b;
        return (block_a & 1) ? (r > other.r) : (r < other.r);
    }
};

const int MAXN = 50005;

int N, M;
int C[MAXN];
vector<Query> queries;
ll ans_num[MAXN], ans_den[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> N >> M;
    for (int i = 1; i <= N; ++i) cin >> C[i];

    queries.resize(M);
    for (int i = 0; i < M; ++i) {
        int l, r;
        cin >> l >> r;
        queries[i] = {l, r, i};
    }

    sort(queries.begin(), queries.end());

    vector<int> color_cnt(N + 2, 0);
    ll same_pairs = 0;
    int cur_l = 1, cur_r = 0;

    for (const auto& q : queries) {
        int l = q.l, r = q.r;
        // Standard Mo order: expand L, expand R, shrink L, shrink R
        while (cur_l > l) {
            --cur_l;
            int c = C[cur_l];
            same_pairs += color_cnt[c];
            color_cnt[c]++;
        }
        while (cur_r < r) {
            ++cur_r;
            int c = C[cur_r];
            same_pairs += color_cnt[c];
            color_cnt[c]++;
        }
        while (cur_l < l) {
            int c = C[cur_l];
            color_cnt[c]--;
            same_pairs -= color_cnt[c];
            ++cur_l;
        }
        while (cur_r > r) {
            int c = C[cur_r];
            color_cnt[c]--;
            same_pairs -= color_cnt[c];
            --cur_r;
        }
        ll len = r - l + 1;
        ll total_pairs = len * (len - 1) / 2;
        if (same_pairs == 0 || total_pairs == 0) {
            ans_num[q.idx] = 0;
            ans_den[q.idx] = 1;
        } else {
            ll g = gcd(same_pairs, total_pairs);
            ans_num[q.idx] = same_pairs / g;
            ans_den[q.idx] = total_pairs / g;
        }
    }

    for (int i = 0; i < M; ++i) {
        cout << ans_num[i] << "/" << ans_den[i] << "\n";
    }
    return 0;
}
