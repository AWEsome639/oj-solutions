#include <bits/stdc++.h>
using namespace std;

struct Mole {
    int x, y, t;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, d, m;
    while (cin >> n >> d >> m) {
        if (n == 0 && d == 0 && m == 0) break;
        
        vector<Mole> moles(m);
        int maxT = 0;
        for (int i = 0; i < m; ++i) {
            cin >> moles[i].x >> moles[i].y >> moles[i].t;
            maxT = max(maxT, moles[i].t);
        }
        
        // candidate positions
        vector<pair<int,int>> pos;
        for (int x = -d; x <= n-1+d; ++x) {
            for (int y = -d; y <= n-1+d; ++y) {
                pos.push_back({x, y});
            }
        }
        int P = (int)pos.size();
        
        // map position to index
        map<pair<int,int>, int> posId;
        for (int i = 0; i < P; ++i) posId[pos[i]] = i;
        
        // allowed pairs
        vector<vector<int>> adj(P); // adj[p] = list of q indices with dist<=d
        vector<vector<int>> pairId(P, vector<int>(P, -1));
        vector<pair<int,int>> pairs;
        for (int p = 0; p < P; ++p) {
            for (int q = 0; q < P; ++q) {
                long long dx = pos[p].first - pos[q].first;
                long long dy = pos[p].second - pos[q].second;
                if (dx*dx + dy*dy <= (long long)d*d) {
                    int id = (int)pairs.size();
                    pairId[p][q] = id;
                    pairs.push_back({p, q});
                    adj[p].push_back(q);
                }
            }
        }
        int numPairs = (int)pairs.size();
        
        // score[t][id]
        vector<vector<int>> score(maxT+1, vector<int>(numPairs, 0));
        for (const auto& mo : moles) {
            int t = mo.t;
            int mx = mo.x, my = mo.y;
            // candidate p within d of mole
            vector<int> candP;
            for (int p = 0; p < P; ++p) {
                long long dx = pos[p].first - mx;
                long long dy = pos[p].second - my;
                if (dx*dx + dy*dy <= (long long)d*d) {
                    candP.push_back(p);
                }
            }
            // candidate q within d of mole
            vector<int> candQ;
            for (int q = 0; q < P; ++q) {
                long long dx = pos[q].first - mx;
                long long dy = pos[q].second - my;
                if (dx*dx + dy*dy <= (long long)d*d) {
                    candQ.push_back(q);
                }
            }
            for (int p : candP) {
                for (int q : candQ) {
                    int id = pairId[p][q];
                    if (id == -1) continue;
                    // check if mole on segment p-q
                    long long ax = pos[q].first - pos[p].first;
                    long long ay = pos[q].second - pos[p].second;
                    long long bx = mx - pos[p].first;
                    long long by = my - pos[p].second;
                    long long cross = ax*by - ay*bx;
                    if (cross != 0) continue;
                    long long dot = bx*(mx - pos[q].first) + by*(my - pos[q].second);
                    if (dot <= 0) {
                        score[t][id]++;
                    }
                }
            }
        }
        
        // DP
        vector<int> dp_prev(P, 0);
        for (int t = 1; t <= maxT; ++t) {
            vector<int> dp_cur(P, 0);
            for (int q = 0; q < P; ++q) {
                int best = 0;
                // iterate over p with dist<=d
                for (int p : adj[q]) { // adj[q] contains p? Actually adj[p] contains q; we need p such that dist(p,q)<=d, so iterate over all p and check
                    // simpler: iterate over all p
                }
                // do it properly
                for (int p = 0; p < P; ++p) {
                    if (pairId[p][q] != -1) {
                        int val = dp_prev[p] + score[t][pairId[p][q]];
                        if (val > best) best = val;
                    }
                }
                dp_cur[q] = best;
            }
            dp_prev = dp_cur;
        }
        
        int ans = 0;
        for (int p = 0; p < P; ++p) ans = max(ans, dp_prev[p]);
        cout << ans << "\n";
    }
    
    return 0;
}
