#include <bits/stdc++.h>
using namespace std;

int main(){
    int N;
    if(scanf("%d", &N)!=1) return 0;
    vector<vector<int>> ch(N + 1);
    for(int i = 2; i <= N; i++){ int a; scanf("%d", &a); ch[a].push_back(i); }
    vector<int> dep(N + 1, 0), order;
    // iterative post-order
    vector<int> st; st.push_back(1);
    vector<int> par(N + 1, 0);
    while(!st.empty()){
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for(int c : ch[v]) st.push_back(c);
    }
    for(int k = (int)order.size() - 1; k >= 0; k--){
        int v = order[k];
        if(ch[v].empty()){ dep[v] = 0; continue; }
        vector<int> vals;
        for(int c : ch[v]) vals.push_back(dep[c]);
        sort(vals.rbegin(), vals.rend());
        int best = 0;
        for(int t = 0; t < (int)vals.size(); t++) best = max(best, vals[t] + t + 1);
        dep[v] = best;
    }
    printf("%d\n", dep[1]);
    return 0;
}
