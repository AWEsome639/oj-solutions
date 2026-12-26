#include <bits/stdc++.h>
using namespace std;
static int bitOf(char ch){
    switch(ch){
        case 'b': case 'B': return 0;
        case 'y': case 'Y': return 1;
        case 'r': case 'R': return 2;
        case 'g': case 'G': return 3;
    }
    return -1;
}
int main(){
    int R,C;
    while(scanf("%d %d",&R,&C)==2){
        if(R==0&&C==0) break;
        vector<string> g(R);
        int sr=-1,sc=-1;
        for(int i=0;i<R;i++){
            char buf[205]; scanf("%s",buf); g[i]=buf;
            for(int j=0;j<C;j++) if(g[i][j]=='*'){ sr=i; sc=j; }
        }
        vector<vector<array<int,16>>> dist(R, vector<array<int,16>>(C));
        for(int i=0;i<R;i++) for(int j=0;j<C;j++) for(int m=0;m<16;m++) dist[i][j][m]=-1;
        queue<array<int,3>> q;
        dist[sr][sc][0]=0; q.push({sr,sc,0});
        int ans=-1;
        int dr[4]={1,-1,0,0}, dc[4]={0,0,1,-1};
        while(!q.empty() && ans==-1){
            auto st=q.front(); q.pop();
            int r=st[0], c=st[1], mask=st[2];
            int d=dist[r][c][mask];
            for(int k=0;k<4;k++){
                int nr=r+dr[k], nc=c+dc[k];
                if(nr<0||nr>=R||nc<0||nc>=C) continue;
                char ch=g[nr][nc];
                if(ch=='#') continue;
                int nmask=mask;
                if(ch>='a'&&ch<='z'){
                    int b=bitOf(ch);
                    if(b>=0) nmask |= (1<<b);
                } else if(ch=='B'||ch=='Y'||ch=='R'||ch=='G'){
                    int b=bitOf(ch);
                    if(!(mask&(1<<b))) continue;
                }
                if(dist[nr][nc][nmask]==-1){
                    dist[nr][nc][nmask]=d+1;
                    if(ch=='X'){ ans=d+1; break; }
                    q.push({nr,nc,nmask});
                }
            }
        }
        if(ans<0) printf("The poor student is trapped!\n");
        else printf("Escape possible in %d steps.\n", ans);
    }
    return 0;
}
