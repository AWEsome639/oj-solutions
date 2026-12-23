#include <bits/stdc++.h>
using namespace std;
struct Query { long long r1, r2; int idx; };
int main() {
    int N;
    string out;
    int caseNo = 0;
    while (scanf("%d", &N) == 1) {
        if (N == 0) break;
        vector<long long> xs(N), ys(N);
        for (int i = 0; i < N; ++i) scanf("%lld %lld", &xs[i], &ys[i]);
        long long ax, ay, bx, by;
        int q;
        scanf("%lld %lld %lld %lld %d", &ax, &ay, &bx, &by, &q);
        vector<Query> queries(q);
        for (int i = 0; i < q; ++i) {
            long long r1, r2;
            scanf("%lld %lld", &r1, &r2);
            queries[i] = {r1 * r1, r2 * r2, i};
        }
        vector<pair<long long,long long>> houses(N);
        for (int i = 0; i < N; ++i) {
            long long dx1 = xs[i] - ax, dy1 = ys[i] - ay;
            long long dx2 = xs[i] - bx, dy2 = ys[i] - by;
            houses[i] = {dx1 * dx1 + dy1 * dy1, dx2 * dx2 + dy2 * dy2};
        }
        sort(houses.begin(), houses.end());
        sort(queries.begin(), queries.end(), [](const Query &a, const Query &b) {
            if (a.r1 != b.r1) return a.r1 < b.r1;
            return a.idx < b.idx;
        });
        vector<long long> vals;
        vals.reserve(N);
        for (auto &h : houses) vals.push_back(h.second);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int K = (int)vals.size();
        vector<int> bit(K + 2, 0);
        auto add = [&](int idx) {
            for (++idx; idx <= K; idx += idx & -idx) ++bit[idx];
        };
        auto sumPrefix = [&](int cnt) {
            int res = 0;
            for (int i = cnt; i > 0; i -= i & -i) res += bit[i];
            return res;
        };
        vector<int> ans(q, 0);
        int ptr = 0;
        for (auto &qq : queries) {
            while (ptr < N && houses[ptr].first <= qq.r1) {
                int idx = (int)(lower_bound(vals.begin(), vals.end(), houses[ptr].second) - vals.begin());
                add(idx);
                ++ptr;
            }
            int cnt = (int)(upper_bound(vals.begin(), vals.end(), qq.r2) - vals.begin());
            ans[qq.idx] = sumPrefix(cnt);
        }
        ++caseNo;
        out += "Case " + to_string(caseNo) + ":\n";
        for (int i = 0; i < q; ++i) {
            out += to_string(ans[i]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
