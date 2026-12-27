#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == -1 && m == -1) break;
        
        vector<string> names(n);
        map<string, int> id;
        for (int i = 0; i < n; ++i) {
            cin >> names[i];
            id[names[i]] = i;
        }
        
        vector<int> prereq(n, 0);
        vector<int> offered(n, 0); // bit0: Fall, bit1: Spring
        for (int i = 0; i < n; ++i) {
            string name;
            char sem;
            int p;
            cin >> name >> sem >> p;
            int idx = id[name];
            if (sem == 'F') offered[idx] = 1;
            else if (sem == 'S') offered[idx] = 2;
            else offered[idx] = 3;
            for (int j = 0; j < p; ++j) {
                string pre;
                cin >> pre;
                prereq[idx] |= (1 << id[pre]);
            }
        }
        
        int full = (1 << n) - 1;
        vector<vector<int>> dist(1 << n, vector<int>(2, -1));
        queue<pair<int, int>> q;
        dist[0][0] = 0;
        q.push({0, 0});
        
        int ans = -1;
        while (!q.empty()) {
            auto cur = q.front();
            q.pop();
            int mask = cur.first;
            int parity = cur.second;
            int d = dist[mask][parity];
            
            if (mask == full) {
                ans = d;
                break;
            }
            
            // Determine eligible courses
            vector<int> eligible;
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) continue;
                if ((prereq[i] & ~mask) != 0) continue;
                if (parity == 0) {
                    if (offered[i] & 1) eligible.push_back(i);
                } else {
                    if (offered[i] & 2) eligible.push_back(i);
                }
            }
            
            if (eligible.empty()) {
                // Wait one semester
                int nmask = mask;
                int npar = parity ^ 1;
                if (dist[nmask][npar] == -1) {
                    dist[nmask][npar] = d + 1;
                    q.push({nmask, npar});
                }
            } else {
                int k = min(m, (int)eligible.size());
                if ((int)eligible.size() <= m) {
                    // Take all eligible
                    int nmask = mask;
                    for (int idx : eligible) nmask |= (1 << idx);
                    int npar = parity ^ 1;
                    if (dist[nmask][npar] == -1) {
                        dist[nmask][npar] = d + 1;
                        q.push({nmask, npar});
                    }
                } else {
                    // Enumerate all subsets of size k
                    int sz = eligible.size();
                    vector<int> comb;
                    for (int i = 0; i < (1 << sz); ++i) {
                        if (__builtin_popcount(i) == k) {
                            int nmask = mask;
                            for (int j = 0; j < sz; ++j) {
                                if (i & (1 << j)) nmask |= (1 << eligible[j]);
                            }
                            int npar = parity ^ 1;
                            if (dist[nmask][npar] == -1) {
                                dist[nmask][npar] = d + 1;
                                q.push({nmask, npar});
                            }
                        }
                    }
                }
            }
        }
        
        cout << "The minimum number of semesters required to graduate is " << ans << ".\n";
    }
    
    return 0;
}
