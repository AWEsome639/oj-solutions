#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 150005;

struct Edge {
    int to;
    int w;
};

struct Bucket {
    vector<int> age;
    vector<long long> pref;

    void build(vector<pair<int, long long> > &a) {
        sort(a.begin(), a.end(), [](const pair<int, long long> &p,
                                    const pair<int, long long> &q) {
            return p.first < q.first;
        });
        age.resize(a.size());
        pref.resize(a.size() + 1);
        pref[0] = 0;
        for (int i = 0; i < (int)a.size(); ++i) {
            age[i] = a[i].first;
            pref[i + 1] = pref[i] + a[i].second;
        }
    }

    pair<int, long long> query(int L, int R) const {
        int l = lower_bound(age.begin(), age.end(), L) - age.begin();
        int r = upper_bound(age.begin(), age.end(), R) - age.begin();
        return make_pair(r - l, pref[r] - pref[l]);
    }
};

int n, q;
long long A;
int age[MAXN];
vector<Edge> g[MAXN];

bool removed[MAXN];
int tmpPar[MAXN];
int subSize[MAXN];
int cenPar[MAXN];

Bucket allBucket[MAXN];
Bucket subBucket[MAXN];
vector<long long> distList[MAXN];

int decompose(int start, int parentCentroid) {
    vector<int> nodes;
    vector<pair<int, int> > st;
    st.push_back(make_pair(start, 0));

    while (!st.empty()) {
        pair<int, int> cur = st.back();
        st.pop_back();
        int u = cur.first;
        int p = cur.second;
        tmpPar[u] = p;
        nodes.push_back(u);

        for (int i = 0; i < (int)g[u].size(); ++i) {
            int v = g[u][i].to;
            if (v == p || removed[v]) continue;
            st.push_back(make_pair(v, u));
        }
    }

    for (int i = 0; i < (int)nodes.size(); ++i) subSize[nodes[i]] = 1;
    for (int i = (int)nodes.size() - 1; i >= 0; --i) {
        int u = nodes[i];
        if (tmpPar[u] != 0) subSize[tmpPar[u]] += subSize[u];
    }

    int total = (int)nodes.size();
    int centroid = -1;

    for (int i = 0; i < (int)nodes.size(); ++i) {
        int u = nodes[i];
        int mx = total - subSize[u];

        for (int j = 0; j < (int)g[u].size(); ++j) {
            int v = g[u][j].to;
            if (removed[v]) continue;
            if (tmpPar[v] == u) {
                if (subSize[v] > mx) mx = subSize[v];
            }
        }

        if (mx * 2 <= total) {
            centroid = u;
            break;
        }
    }

    removed[centroid] = true;
    cenPar[centroid] = parentCentroid;
    distList[centroid].push_back(0);

    vector<pair<int, long long> > allTmp;
    allTmp.push_back(make_pair(age[centroid], 0LL));

    for (int i = 0; i < (int)g[centroid].size(); ++i) {
        int nb = g[centroid][i].to;
        if (removed[nb]) continue;

        int firstWeight = g[centroid][i].w;
        vector<pair<int, long long> > branchTmp;
        vector<tuple<int, int, long long> > st2;
        st2.push_back(make_tuple(nb, centroid, (long long)firstWeight));

        while (!st2.empty()) {
            tuple<int, int, long long> cur = st2.back();
            st2.pop_back();

            int u = get<0>(cur);
            int p = get<1>(cur);
            long long d = get<2>(cur);

            branchTmp.push_back(make_pair(age[u], d));
            allTmp.push_back(make_pair(age[u], d));
            distList[u].push_back(d);

            for (int j = 0; j < (int)g[u].size(); ++j) {
                int v = g[u][j].to;
                if (v == p || removed[v]) continue;
                st2.push_back(make_tuple(v, u, d + (long long)g[u][j].w));
            }
        }

        int childCentroid = decompose(nb, centroid);
        subBucket[childCentroid].build(branchTmp);
    }

    allBucket[centroid].build(allTmp);
    return centroid;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q >> A;
    for (int i = 1; i <= n; ++i) cin >> age[i];

    for (int i = 1; i < n; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        g[a].push_back(Edge{b, c});
        g[b].push_back(Edge{a, c});
    }

    decompose(1, 0);

    long long ans = 0;

    for (int qi = 0; qi < q; ++qi) {
        int u;
        long long a, b;
        cin >> u >> a >> b;

        if (qi == 0) {
            a %= A;
            b %= A;
        } else {
            a = (a + ans) % A;
            b = (b + ans) % A;
        }

        int L = (int)min(a, b);
        int R = (int)max(a, b);

        ans = 0;
        int idx = (int)distList[u].size() - 1;

        for (int c = u; c != 0; c = cenPar[c], --idx) {
            long long du = distList[u][idx];
            pair<int, long long> cur = allBucket[c].query(L, R);
            ans += du * (long long)cur.first + cur.second;

            if (cenPar[c] != 0) {
                long long dp = distList[u][idx - 1];
                pair<int, long long> bad = subBucket[c].query(L, R);
                ans -= dp * (long long)bad.first + bad.second;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
