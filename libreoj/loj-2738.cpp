#include <bits/stdc++.h>
using namespace std;
int R,C;
vector<string> g;
int main(){
    scanf("%d%d",&R,&C);
    g.resize(R+1);
    for(int i=1;i<=R;i++){ char buf[1005]; scanf("%s",buf); g[i]=" "+string(buf); }
    int r1,c1,r2,c2; scanf("%d%d%d%d",&r1,&c1,&r2,&c2);
    vector<vector<int>> rowL(R+1,vector<int>(C+1)), rowR(R+1,vector<int>(C+1));
    vector<vector<int>> colU(R+1,vector<int>(C+1)), colD(R+1,vector<int>(C+1));
    for(int r=1;r<=R;r++){
        int last=0;
        for(int c=1;c<=C;c++){ if(g[r][c]=='#') last=c; else rowL[r][c]=last+1; }
        last=C+1;
        for(int c=C;c>=1;c--){ if(g[r][c]=='#') last=c; else rowR[r][c]=last-1; }
    }
    for(int c=1;c<=C;c++){
        int last=0;
        for(int r=1;r<=R;r++){ if(g[r][c]=='#') last=r; else colU[r][c]=last+1; }
        last=R+1;
        for(int r=R;r>=1;r--){ if(g[r][c]=='#') last=r; else colD[r][c]=last-1; }
    }
    const int INF=1e9;
    vector<vector<int>> dist(R+1,vector<int>(C+1,INF));
    priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> pq;
    dist[r1][c1]=0; pq.push({0,{r1,c1}});
    int dx[4]={-1,1,0,0}, dy[4]={0,0,-1,1};
    while(!pq.empty()){
        pair<int,pair<int,int> > top=pq.top();pq.pop();
        int d=top.first;
        pair<int,int> pt=top.second;
        int r=pt.first,c=pt.second;
        if(d!=dist[r][c]) continue;
        if(r==r2&&c==c2) break;
        // the original wrote (rowL[r][c], c) for horizontal slides: a column used as a row.
        int t[4][2]={{r,rowL[r][c]},{r,rowR[r][c]},{colU[r][c],c},{colD[r][c],c}};
        for(int i=0;i<4;i++){
            int nr=t[i][0],nc=t[i][1];
            if(nr<1||nr>R||nc<1||nc>C||g[nr][nc]=='#') continue;
            if(d+1<dist[nr][nc]){dist[nr][nc]=d+1;pq.push({dist[nr][nc],{nr,nc}});}
        }
        for(int i=0;i<4;i++){
            int nr=r+dx[i],nc=c+dy[i];
            if(nr<1||nr>R||nc<1||nc>C||g[nr][nc]=='#') continue;
            if(d+2<dist[nr][nc]){dist[nr][nc]=d+2;pq.push({dist[nr][nc],{nr,nc}});}
        }
    }
    printf("%d\n",dist[r2][c2]==INF?-1:dist[r2][c2]);
    return 0;
}
// Time: O(R*C log(R*C)), Memory: O(R*C)
