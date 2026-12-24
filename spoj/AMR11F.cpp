#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Bridge {
    int b1, f1, b2, f2;
    ll t;
};

struct Tower {
    vector<int> floor;
    vector<int> id;
    vector<vector<ll>> pref;
    vector<vector<ll>> suff;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, F, M;
        cin >> N >> F >> M;

        vector<Bridge> bridges(M);
        vector<vector<int>> floors(N);

        for (int i = 0; i < N; ++i) {
            floors[i].push_back(1);
        }

        for (int i = 0; i < M; ++i) {
            cin >> bridges[i].b1 >> bridges[i].f1
                >> bridges[i].b2 >> bridges[i].f2 >> bridges[i].t;
            --bridges[i].b1;
            --bridges[i].b2;

            floors[bridges[i].b1].push_back(bridges[i].f1);
            floors[bridges[i].b2].push_back(bridges[i].f2);
        }

        vector<Tower> tw(N);
        vector<int> nodeFloor;

        for (int i = 0; i < N; ++i) {
            sort(floors[i].begin(), floors[i].end());
            floors[i].erase(unique(floors[i].begin(), floors[i].end()),
                            floors[i].end());

            tw[i].floor = floors[i];

            for (int f : floors[i]) {
                tw[i].id.push_back((int)nodeFloor.size());
                nodeFloor.push_back(f);
            }
        }

        int K = (int)nodeFloor.size();
        const ll INF = (1LL << 60);

        vector<vector<ll>> dist(K, vector<ll>(K, INF));

        for (int i = 0; i < K; ++i) {
            dist[i][i] = 0;
        }

        for (int i = 0; i < N; ++i) {
            int sz = (int)tw[i].floor.size();

            for (int j = 0; j + 1 < sz; ++j) {
                int u = tw[i].id[j];
                int v = tw[i].id[j + 1];
                ll w = (ll)tw[i].floor[j + 1] - tw[i].floor[j];

                if (w < dist[u][v]) {
                    dist[u][v] = dist[v][u] = w;
                }
            }
        }

        for (int i = 0; i < N; ++i) {
            int u = tw[i].id[0];
            int v = tw[(i + 1) % N].id[0];

            dist[u][v] = dist[v][u] = 1;
        }

        for (int i = 0; i < M; ++i) {
            int b1 = bridges[i].b1;
            int f1 = bridges[i].f1;
            int b2 = bridges[i].b2;
            int f2 = bridges[i].f2;

            int p1 = (int)(lower_bound(tw[b1].floor.begin(),
                                       tw[b1].floor.end(), f1) -
                           tw[b1].floor.begin());

            int p2 = (int)(lower_bound(tw[b2].floor.begin(),
                                       tw[b2].floor.end(), f2) -
                           tw[b2].floor.begin());

            int u = tw[b1].id[p1];
            int v = tw[b2].id[p2];
            ll w = bridges[i].t;

            if (w < dist[u][v]) {
                dist[u][v] = dist[v][u] = w;
            }
        }

        for (int k = 0; k < K; ++k) {
            for (int i = 0; i < K; ++i) {
                if (dist[i][k] == INF) continue;

                ll dik = dist[i][k];

                for (int j = 0; j < K; ++j) {
                    if (dist[k][j] == INF) continue;

                    ll nd = dik + dist[k][j];

                    if (nd < dist[i][j]) {
                        dist[i][j] = nd;
                    }
                }
            }
        }

        for (int a = 0; a < N; ++a) {
            int na = (int)tw[a].floor.size();

            tw[a].pref.assign(na, vector<ll>(K, INF));
            tw[a].suff.assign(na, vector<ll>(K, INF));

            for (int j = 0; j < K; ++j) {
                ll cur = INF;

                for (int p = 0; p < na; ++p) {
                    int u = tw[a].id[p];
                    ll val = dist[u][j] - (ll)tw[a].floor[p];

                    if (val < cur) cur = val;

                    tw[a].pref[p][j] = cur;
                }

                cur = INF;

                for (int p = na - 1; p >= 0; --p) {
                    int u = tw[a].id[p];
                    ll val = dist[u][j] + (ll)tw[a].floor[p];

                    if (val < cur) cur = val;

                    tw[a].suff[p][j] = cur;
                }
            }
        }

        int Q;
        cin >> Q;

        while (Q--) {
            int qb, qf, qbj, qfj;
            cin >> qb >> qf >> qbj >> qfj;
            --qb;
            --qbj;

            ll ans;

            if (qb == qbj) {
                ans = llabs((ll)qf - (ll)qfj);
            } else {
                ans = INF;
            }

            Tower &ta = tw[qb];

            int p = (int)(upper_bound(ta.floor.begin(), ta.floor.end(), qf) -
                          ta.floor.begin()) -
                    1;

            int na = (int)ta.floor.size();

            for (int j : tw[qbj].id) {
                ll best = INF;

                if (p >= 0) {
                    ll v = (ll)qf + ta.pref[p][j];

                    if (v < best) best = v;
                }

                if (p + 1 < na) {
                    ll v = -(ll)qf + ta.suff[p + 1][j];

                    if (v < best) best = v;
                }

                ll cand = best + llabs((ll)qfj - (ll)nodeFloor[j]);

                if (cand < ans) {
                    ans = cand;
                }
            }

            cout << ans << '\n';
        }
    }

    return 0;
}
