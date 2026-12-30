#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    mt19937 rng(987654321);
    for(int tc=1; tc<=T; tc++){
        int N,K; cin>>N>>K;
        int M=(N-1)*K;
        vector<pair<int,int>> edges(M);
        vector<vector<int>> out(N);
        for(int i=0;i<M;i++){
            int x,y; cin>>x>>y;
            edges[i]={x,y};
            out[x].push_back(i);
        }
        vector<char> active(M);
        vector<vector<int>> res(K);
        vector<int> orderPos(N), vis(N), nextIdx(N), st;
        bool done=false;
        long long tries=0;
        while(!done){
            tries++;
            fill(active.begin(),active.end(),1);
            // create randomized adjacency order by storing current positions? shuffle out lists? don't modify out permanently; build flat order per vertex once per trial expensive but ok
            // We'll create a randomized start offset per vertex and pick edges round-robin? Simpler copy edge order index arrays.
            vector<vector<int>> ord(N);
            for(int u=0;u<N;u++){
                ord[u]=out[u];
                shuffle(ord[u].begin(), ord[u].end(), rng);
            }
            bool ok=true;
            for(int c=0;c<K;c++){
                fill(vis.begin(),vis.end(),0);
                fill(nextIdx.begin(),nextIdx.end(),0);
                vis[0]=1;
                st.clear(); st.push_back(0);
                int cnt=0;
                vector<int> tree; tree.reserve(N-1);
                while(!st.empty()){
                    int u=st.back();
                    auto &lst=ord[u];
                    int &idx=nextIdx[u];
                    bool found=false;
                    while(idx<(int)lst.size()){
                        int eid=lst[idx++];
                        if(!active[eid]) continue;
                        int v=edges[eid].second;
                        if(vis[v]) continue;
                        vis[v]=1; tree.push_back(eid); st.push_back(v); cnt++; found=true; break;
                    }
                    if(!found) st.pop_back();
                }
                if(cnt!=N-1){ ok=false; break; }
                for(int eid:tree) active[eid]=0;
                res[c]=tree;
            }
            if(ok) done=true;
        }
        cout<<"Case "<<tc<<":\n";
        for(int c=0;c<K;c++){
            for(int i=0;i<N-1;i++){
                if(i) cout<<' ';
                cout<<res[c][i];
            }
            cout<<'\n';
        }
    }
    return 0;
}
