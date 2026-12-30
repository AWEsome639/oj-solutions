#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
using namespace std;
int main(){
    int S;
    while(scanf("%d",&S)==1 && S!=0){
        static int deg[305];
        static int adj[305][305];
        memset(deg,0,sizeof(deg));
        for(int i=0;i<S;i++){
            int a,b; scanf("%d %d",&a,&b);
            if(a==b) continue;
            if(deg[a]<300) adj[a][deg[a]++]=b;
            if(deg[b]<300) adj[b][deg[b]++]=a;
        }
        int id[305]; memset(id,-1,sizeof(id));
        vector<int> vars;
        for(int i=0;i<=290;i++) if(deg[i]>0){ id[i]=(int)vars.size(); vars.push_back(i); }
        int n=(int)vars.size();
        static double A[305][310];
        for(int r=0;r<n;r++){
            for(int c=0;c<=n;c++) A[r][c]=0.0;
            int u=vars[r];
            A[r][r]=1.0;
            int toHotel=0;
            for(int k=0;k<deg[u];k++){
                int v=adj[u][k];
                if(v==300) toHotel++;
                else if(v>290) continue;
                else if(id[v]>=0) A[r][id[v]]-=1.0/deg[u];
            }
            A[r][n]=toHotel/(double)deg[u];
        }
        for(int c=0;c<n;c++){
            int p=c;
            for(int r=c+1;r<n;r++) if(fabs(A[r][c])>fabs(A[p][c])) p=r;
            if(fabs(A[p][c])<1e-12) continue;
            if(p!=c) for(int k=c;k<=n;k++){ double t=A[c][k]; A[c][k]=A[p][k]; A[p][k]=t; }
            double d=A[c][c];
            for(int k=c;k<=n;k++) A[c][k]/=d;
            for(int r=0;r<n;r++){
                if(r==c) continue;
                double f=A[r][c];
                if(f==0.0) continue;
                for(int k=c;k<=n;k++) A[r][k]-=f*A[c][k];
            }
        }
        double ans = id[0]>=0 ? A[id[0]][n] : (deg[0]>0?0.0:0.0);
        if(ans<0) ans=0;
        if(ans>1) ans=1;
        if(ans<0.0005) ans=0.0;
        printf("%.3f\n", ans);
    }
    return 0;
}
