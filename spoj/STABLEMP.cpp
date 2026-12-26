#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<vector<int>> wrank(n+1, vector<int>(n+1));
        for(int w=1;w<=n;w++){
            int idx; scanf("%d",&idx);
            for(int k=1;k<=n;k++){
                int m; scanf("%d",&m);
                wrank[w][m]=k;
            }
        }
        vector<vector<int>> pref(n+1, vector<int>(n));
        for(int m=1;m<=n;m++){
            int idx; scanf("%d",&idx);
            for(int k=0;k<n;k++) scanf("%d",&pref[m][k]);
        }
        vector<int> wife(n+1,0), husband(n+1,0), nxt(n+1,0);
        queue<int> q;
        for(int m=1;m<=n;m++) q.push(m);
        while(!q.empty()){
            int m=q.front(); q.pop();
            int w=pref[m][nxt[m]++];
            if(husband[w]==0){
                husband[w]=m; wife[m]=w;
            } else if(wrank[w][m] < wrank[w][husband[w]]){
                int old=husband[w];
                wife[old]=0;
                q.push(old);
                husband[w]=m; wife[m]=w;
            } else {
                q.push(m);
            }
        }
        for(int m=1;m<=n;m++) printf("%d %d\n", m, wife[m]);
    }
    return 0;
}
