#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,Q; cin >> N >> Q;
    vector<long long> D(N+1), C(N+1);
    for(int i=1;i<=N;i++) cin >> D[i] >> C[i];
    vector<int> nxt(N+1,0);
    stack<int> st;
    for(int i=N;i>=1;i--){
        while(!st.empty() && D[st.top()] <= D[i]) st.pop();
        if(!st.empty()) nxt[i] = st.top();
        st.push(i);
    }
    int LOG = 20;
    vector<vector<int>> up(LOG, vector<int>(N+1,0));
    vector<vector<long long>> cap(LOG, vector<long long>(N+1,0));
    for(int i=1;i<=N;i++){
        up[0][i] = nxt[i];
        cap[0][i] = C[i];
    }
    for(int k=1;k<LOG;k++){
        for(int i=1;i<=N;i++){
            int mid = up[k-1][i];
            up[k][i] = mid ? up[k-1][mid] : 0;
            cap[k][i] = cap[k-1][i] + (mid ? cap[k-1][mid] : 0);
        }
    }
    while(Q--){
        int R; long long V; cin >> R >> V;
        int cur = R;
        for(int k=LOG-1;k>=0;k--){
            if(up[k][cur] != 0 && cap[k][cur] < V){
                V -= cap[k][cur];
                cur = up[k][cur];
            }
        }
        if(V <= C[cur]) cout << cur << '\n';
        else cout << 0 << '\n';
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N log N)
