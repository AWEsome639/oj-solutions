#include <bits/stdc++.h>
using namespace std;

// Peel stars from the tree:
//   in the residual tree a degree-1 vertex is a still-unused leaf, so its only
//   remaining neighbour must be the centre of its star; the centre's ORIGINAL
//   degree is exactly that star's level. Remove the centre with all its leaves
//   and repeat. A leaf is always removed together with its centre, so the
//   residual degree of a centre never changes. Candidates live in a stack, so
//   the whole peeling is O(N).

int main(){
    int N;
    if(!(cin >> N)) return 0;
    vector<vector<int>> g(N);
    for(int i = 0; i < N - 1; i++){
        int u, v; cin >> u >> v; --u; --v;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<int> origDeg(N), cur(N);
    for(int i = 0; i < N; i++){ origDeg[i] = (int)g[i].size(); cur[i] = origDeg[i]; }
    vector<char> alive(N, 1);
    vector<int> stk;
    stk.reserve(N);
    for(int i = 0; i < N; i++) if(cur[i] <= 1) stk.push_back(i);
    vector<int> levels;
    while(!stk.empty()){
        int u = stk.back(); stk.pop_back();
        if(!alive[u] || cur[u] > 1 || cur[u] == 0) continue;
        int v = -1;
        for(int w : g[u]) if(alive[w]){ v = w; break; }
        if(v < 0){ alive[u] = 0; continue; }
        levels.push_back(origDeg[v]);                      // star centred at v
        alive[v] = 0;
        for(int w : g[v]){
            if(!alive[w]) continue;
            alive[w] = 0;                                  // w is a leaf of v
            for(int x : g[w]) if(alive[x]){
                cur[x]--;
                if(cur[x] <= 1) stk.push_back(x);
            }
        }
        cur[v] = 0;
    }
    sort(levels.begin(), levels.end());
    for(size_t i = 0; i < levels.size(); i++){
        if(i) cout << ' ';
        cout << levels[i];
    }
    cout << "\n";
    return 0;
}
