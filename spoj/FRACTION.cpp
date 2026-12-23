#include <bits/stdc++.h>
using namespace std;

struct QueryRef {
    int idx;
    int test;
    int pos;
};

struct GroupState {
    int n;
    vector<QueryRef>* qs;
    int ptr;
    int cnt;
    bool done;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    vector<int> N(t);
    vector<vector<int>> queryIndex(t);
    int maxN = 0;

    for (int tc = 0; tc < t; ++tc) {
        int M;
        cin >> N[tc] >> M;
        queryIndex[tc].resize(M);
        for (int j = 0; j < M; ++j) {
            cin >> queryIndex[tc][j];
        }
        if (N[tc] > maxN) maxN = N[tc];
    }

    vector<vector<QueryRef>> groups(maxN + 1);
    for (int tc = 0; tc < t; ++tc) {
        int n = N[tc];
        for (int j = 0; j < (int)queryIndex[tc].size(); ++j) {
            groups[n].push_back(QueryRef{queryIndex[tc][j], tc, j});
        }
    }

    vector<vector<pair<int, int>>> answer(t);
    for (int tc = 0; tc < t; ++tc) {
        answer[tc].assign(queryIndex[tc].size(), make_pair(0, 1));
    }

    vector<GroupState> states;
    for (int n = 1; n <= maxN; ++n) {
        if (!groups[n].empty()) {
            sort(groups[n].begin(), groups[n].end(),
                 [](const QueryRef& a, const QueryRef& b) {
                     return a.idx < b.idx;
                 });
            states.push_back(GroupState{n, &groups[n], 0, 0, false});
        }
    }

    sort(states.begin(), states.end(),
         [](const GroupState& a, const GroupState& b) {
             return a.n > b.n;
         });

    int active = (int)states.size();

    auto processFraction = [&](int num, int den) {
        for (auto& st : states) {
            if (st.n < den) break;
            if (st.done) continue;

            ++st.cnt;

            while (st.ptr < (int)st.qs->size() &&
                   (*st.qs)[st.ptr].idx == st.cnt) {
                const QueryRef& q = (*st.qs)[st.ptr];
                answer[q.test][q.pos] = make_pair(num, den);
                ++st.ptr;
            }

            if (st.ptr == (int)st.qs->size()) {
                st.done = true;
                --active;
            }
        }
    };

    if (active > 0) {
        // First Farey fraction: 0/1.
        processFraction(0, 1);

        int a = 0, b = 1, c = 1, d = maxN;
        while (active > 0 && c <= maxN) {
            int k = (maxN + b) / d;
            int na = c;
            int nb = d;
            int nc = k * c - a;
            int nd = k * d - b;
            a = na;
            b = nb;
            c = nc;
            d = nd;
            processFraction(a, b);
        }
    }

    for (int tc = 0; tc < t; ++tc) {
        for (int j = 0; j < (int)answer[tc].size(); ++j) {
            cout << answer[tc][j].first << '/' << answer[tc][j].second << '\n';
        }
    }

    return 0;
}
