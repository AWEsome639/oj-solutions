#include <bits/stdc++.h>
using namespace std;
static bitset<160> R[160];
static int pa[128], pb[128];
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    for(int tc=1; tc<=T; ++tc){
        int n; 
        if(scanf("%d",&n)!=1) return 0;
        int mx=-1, edges=0;
        for(int e=0;e<n;e++){
            scanf("%d %d",&pa[e],&pb[e]);
            mx=max(mx,max(pa[e],pb[e]));
        }
        int m=max(n,mx+1);
        if(m>150) m=150;
        for(int i=0;i<m;i++) R[i].reset();
        for(int e=0;e<n;e++){
            int a=pa[e], b=pb[e];
            if(a<0||b<0||a>=m||b>=m) continue;
            if(!R[a].test(b)){ R[a].set(b); edges++; }
        }
        for(int k=0;k<m;k++)
            for(int i=0;i<m;i++)
                if(R[i].test(k)) R[i]|=R[k];
        long long cl=0;
        for(int i=0;i<m;i++) cl += (long long)R[i].count();
        printf("Case #%d: %lld\n", tc, cl - (long long)edges);
    }
    return 0;
}
