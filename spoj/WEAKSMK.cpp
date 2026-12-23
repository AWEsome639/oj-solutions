#include <bits/stdc++.h>
using namespace std;
struct State {
    int next[26];
    int link, len, occ;
    State() { memset(next, -1, sizeof(next)); link = -1; len = 0; occ = 0; }
};
static inline int readInt() {
    int x = 0, c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}
int main() {
    int T = readInt();
    string out;
    while (T--) {
        int N = readInt(), Q = readInt();
        static char sbuf[10005];
        scanf("%s", sbuf);
        vector<State> st(2 * N + 5);
        int sz = 1, last = 0;
        st[0] = State();
        for (int i = 0; i < N; ++i) {
            int c = sbuf[i] - 'a';
            int cur = sz++;
            st[cur] = State();
            st[cur].len = st[last].len + 1;
            st[cur].occ = 1;
            int p = last;
            while (p != -1 && st[p].next[c] == -1) { st[p].next[c] = cur; p = st[p].link; }
            if (p == -1) st[cur].link = 0;
            else {
                int q = st[p].next[c];
                if (st[p].len + 1 == st[q].len) st[cur].link = q;
                else {
                    int clone = sz++;
                    st[clone] = st[q];
                    st[clone].len = st[p].len + 1;
                    st[clone].occ = 0;
                    while (p != -1 && st[p].next[c] == q) { st[p].next[c] = clone; p = st[p].link; }
                    st[q].link = clone;
                    st[cur].link = clone;
                }
            }
            last = cur;
        }
        vector<int> cntlen(N + 1, 0), order(sz);
        for (int i = 0; i < sz; ++i) cntlen[st[i].len]++;
        for (int i = 1; i <= N; ++i) cntlen[i] += cntlen[i - 1];
        for (int i = sz - 1; i >= 0; --i) order[--cntlen[st[i].len]] = i;
        for (int i = sz - 1; i >= 1; --i) {
            int v = order[i];
            if (st[v].link >= 0) st[st[v].link].occ += st[v].occ;
        }
        vector<vector<pair<int,int>>> intervals(N + 1);
        for (int v = 1; v < sz; ++v) {
            int X = st[v].occ;
            int lo = st[st[v].link].len + 1;
            int hi = st[v].len;
            intervals[X].push_back({lo, hi});
        }
        vector<int> qL(Q), qX(Q);
        vector<vector<pair<int,int>>> qbyX(N + 1);
        vector<long long> ansq(Q, 0);
        for (int i = 0; i < Q; ++i) {
            qL[i] = readInt(); qX[i] = readInt();
            if (qL[i] >= 1 && qL[i] <= N && qX[i] >= 1 && qX[i] <= N)
                qbyX[qX[i]].push_back({qL[i], i});
        }
        for (int X = 1; X <= N; ++X) {
            if (qbyX[X].empty()) continue;
            auto &iv = intervals[X];
            sort(iv.begin(), iv.end());
            auto &qs = qbyX[X];
            sort(qs.begin(), qs.end());
            priority_queue<int, vector<int>, greater<int>> pq;
            size_t ptr = 0;
            for (auto &qq : qs) {
                int L = qq.first;
                while (ptr < iv.size() && iv[ptr].first <= L) { pq.push(iv[ptr].second); ptr++; }
                while (!pq.empty() && pq.top() < L) pq.pop();
                ansq[qq.second] = (long long)pq.size();
            }
        }
        for (int i = 0; i < Q; ++i) { out += to_string(ansq[i]); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
