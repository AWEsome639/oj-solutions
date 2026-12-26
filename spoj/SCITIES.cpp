#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int C1,C2; scanf("%d %d",&C1,&C2);
        int N=max(C1,C2);
        static int w[105][105];
        for(int i=0;i<=N;i++) for(int j=0;j<=N;j++) w[i][j]=0;
        int a,b,g;
        while(scanf("%d %d %d",&a,&b,&g)==3){
            if(a==0&&b==0&&g==0) break;
            w[a][b]=max(w[a][b],g);
        }
        // Hungarian for maximum weight, 1-indexed, square N x N
        static int u[105], v[105], p[105], way[105];
        for(int i=0;i<=N;i++){ u[i]=v[i]=p[i]=way[i]=0; }
        for(int i=1;i<=N;i++){
            p[0]=i;
            int j0=0;
            vector<int> minv(N+1, INT_MAX);
            vector<char> used(N+1, false);
            do{
                used[j0]=true;
                int i0=p[j0];
                int delta=INT_MAX, j1=0;
                for(int j=1;j<=N;j++) if(!used[j]){
                    int cur = -w[i0][j] - u[i0] - v[j];
                    if(cur<minv[j]){ minv[j]=cur; way[j]=j0; }
                    if(minv[j]<delta){ delta=minv[j]; j1=j; }
                }
                for(int j=0;j<=N;j++){
                    if(used[j]){ u[p[j]]+=delta; v[j]-=delta; }
                    else minv[j]-=delta;
                }
                j0=j1;
            } while(p[j0]!=0);
            do{
                int j1=way[j0];
                p[j0]=p[j1];
                j0=j1;
            } while(j0);
        }
        int ans=0;
        for(int j=1;j<=N;j++){
            if(p[j]<=C1 && j<=C2) ans += w[p[j]][j];
        }
        printf("%d\n", ans);
    }
    return 0;
}
