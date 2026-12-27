#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    long long S=1LL*N*(N+1)*(2*N+1)/6;
    int T=(int)(S/4);
    mt19937 rng(987654321u);
    for(int attempt=0; attempt<10000; attempt++){
        vector<vector<int>> groups(4);
        vector<int> cur(N);
        iota(cur.begin(), cur.end(), 1);
        bool ok=true;
        for(int g=0; g<3 && ok; g++){
            shuffle(cur.begin(), cur.end(), rng);
            vector<char> reach(T+1,0);
            vector<int> par(T+1,-1);
            reach[0]=1;
            for(int idx=0; idx<(int)cur.size(); idx++){
                int w=cur[idx]*cur[idx];
                if(w>T) continue;
                for(int s=T; s>=w; s--){
                    if(!reach[s] && reach[s-w]){
                        reach[s]=1; par[s]=idx;
                    }
                }
            }
            if(!reach[T]){ ok=false; break; }
            vector<char> used(cur.size(),0);
            int s=T;
            while(s>0){
                int idx=par[s];
                if(idx<0){ ok=false; break; }
                used[idx]=1;
                s -= cur[idx]*cur[idx];
            }
            if(!ok) break;
            vector<int> nxt;
            for(int idx=0; idx<(int)cur.size(); idx++){
                if(used[idx]) groups[g].push_back(cur[idx]);
                else nxt.push_back(cur[idx]);
            }
            cur.swap(nxt);
        }
        if(!ok) continue;
        groups[3]=cur;
        bool valid=true;
        long long sumcnt=0;
        for(int g=0; g<4; g++){
            long long sm=0;
            for(int x: groups[g]) sm += 1LL*x*x;
            if(sm!=T) valid=false;
            sumcnt += groups[g].size();
        }
        if(!valid || sumcnt!=N) continue;
        printf("%d %d %d %d\n", (int)groups[0].size(), (int)groups[1].size(), (int)groups[2].size(), (int)groups[3].size());
        for(int g=0; g<4; g++){
            for(size_t i=0;i<groups[g].size();i++){
                if(i) putchar(' ');
                printf("%d", groups[g][i]);
            }
            putchar('\n');
        }
        return 0;
    }
    return 0;
}
