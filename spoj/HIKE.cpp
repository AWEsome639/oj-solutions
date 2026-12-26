#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    while(scanf("%d",&n)==1 && n!=0){
        int p[3];
        scanf("%d %d %d",&p[0],&p[1],&p[2]);
        for(int i=0;i<3;i++) p[i]--;
        static char m[55][55];
        for(int i=0;i<n;i++) for(int j=0;j<n;j++){ char c; scanf(" %c",&c); m[i][j]=c; }
        int total=n*n*n;
        vector<int> dist(total,-1);
        auto enc=[&](int a,int b,int c){ return (a*n+b)*n+c; };
        queue<int> q;
        int start=enc(p[0],p[1],p[2]);
        dist[start]=0; q.push(start);
        int ans=-1;
        while(!q.empty()){
            int cur=q.front(); q.pop();
            int c=cur%n; int tmp=cur/n; int b=tmp%n; int a=tmp/n;
            int d=dist[cur];
            if(a==b && b==c){ ans=d; break; }
            // move piece 0: color between b,c
            char t=m[b][c];
            for(int x=0;x<n;x++) if(m[a][x]==t){
                int ns=enc(x,b,c);
                if(dist[ns]==-1){ dist[ns]=d+1; q.push(ns); }
            }
            t=m[a][c];
            for(int x=0;x<n;x++) if(m[b][x]==t){
                int ns=enc(a,x,c);
                if(dist[ns]==-1){ dist[ns]=d+1; q.push(ns); }
            }
            t=m[a][b];
            for(int x=0;x<n;x++) if(m[c][x]==t){
                int ns=enc(a,b,x);
                if(dist[ns]==-1){ dist[ns]=d+1; q.push(ns); }
            }
        }
        if(ans<0) printf("impossible\n"); else printf("%d\n", ans);
    }
    return 0;
}
