#include <bits/stdc++.h>
using namespace std;

struct Node {
    int td1, td2;
    int l, r;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<Node> v(n);
        vector<int> depth(n, 0);
        
        for (int i = 0; i < n; ++i) {
            cin >> v[i].l >> v[i].r;
            v[i].td1 = v[i].td2 = -1;
        }
        
        // compute depths
        for (int i = 0; i < n; ++i) {
            if (v[i].l > 0) depth[v[i].l - 1] = depth[i] + 1;
            if (v[i].r > 0) depth[v[i].r - 1] = depth[i] + 1;
        }
        
        bool possible = true;
        
        // bottom-up
        for (int i = n - 1; i >= 0; --i) {
            auto insert = [&](int d) {
                if (d < 0) return true;
                if (v[i].td1 == d || v[i].td2 == d) return true;
                if (v[i].td1 == -1) {
                    v[i].td1 = d;
                    return true;
                }
                if (v[i].td2 == -1) {
                    v[i].td2 = d;
                    if (v[i].td2 < v[i].td1) swap(v[i].td1, v[i].td2);
                    return true;
                }
                return false;
            };
            
            if (v[i].l == -1) {
                if (!insert(depth[i])) { possible = false; break; }
            } else {
                int c = v[i].l - 1;
                if (!insert(v[c].td1)) { possible = false; break; }
                if (!insert(v[c].td2)) { possible = false; break; }
            }
            
            if (v[i].r == -1) {
                if (!insert(depth[i])) { possible = false; break; }
            } else {
                int c = v[i].r - 1;
                if (!insert(v[c].td1)) { possible = false; break; }
                if (!insert(v[c].td2)) { possible = false; break; }
            }
        }
        
        if (!possible) {
            cout << -1 << "\n";
            continue;
        }
        
        if (v[0].td2 != -1 && v[0].td2 - v[0].td1 != 1) {
            cout << -1 << "\n";
            continue;
        }
        
        int steps = 0;
        int cur = 0;
        while (true) {
            if (v[cur].td2 == -1) {
                cout << steps << "\n";
                break;
            }
            
            bool hasL = (v[cur].l != -1);
            bool hasR = (v[cur].r != -1);
            
            if (hasL && hasR) {
                int lc = v[cur].l - 1;
                int rc = v[cur].r - 1;
                if (v[lc].td2 >= 0 && v[rc].td2 >= 0) {
                    cout << -1 << "\n";
                    break;
                }
                if (v[lc].td2 >= 0) {
                    if (v[lc].td2 == v[rc].td1) ++steps;
                    cur = lc;
                } else if (v[rc].td2 >= 0) {
                    if (v[rc].td1 == v[lc].td1) ++steps;
                    cur = rc;
                } else {
                    if (v[lc].td1 < v[rc].td1) ++steps;
                    cout << steps << "\n";
                    break;
                }
            } else if (hasL) {
                cur = v[cur].l - 1;
            } else if (hasR) {
                ++steps;
                cur = v[cur].r - 1;
            } else {
                // both toys, should not happen because td2 != -1
                cout << -1 << "\n";
                break;
            }
        }
    }
    
    return 0;
}
