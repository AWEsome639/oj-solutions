#include <bits/stdc++.h>
using namespace std;
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,M; if(!(cin>>N>>M)) return 0;
    const long long INF=(long long)1e15;
    vector<vector<long long>> d(N, vector<long long>(N, INF));
    for(int i=0;i<N;i++) d[i][i]=0;
    for(int i=0;i<M;i++){int a,b,c;cin>>a>>b>>c;a--;b--;d[a][b]=min(d[a][b],(long long)c);d[b][a]=d[a][b];}
    for(int k=0;k<N;k++) for(int i=0;i<N;i++){ if(d[i][k]==INF) continue; for(int j=0;j<N;j++) if(d[k][j]!=INF){ long long v=d[i][k]+d[k][j]; if(v<d[i][j]) d[i][j]=v; } }
    int K; cin>>K;
    for(int qi=0;qi<K;qi++){
        int x,y; long long z; cin>>x>>y>>z; x--;y--;
        if(z<d[x][y]){
            d[x][y]=z; d[y][x]=z;
            for(int i=0;i<N;i++) for(int j=0;j<N;j++){
                if(d[i][x]<INF && d[y][j]<INF){ long long v1=d[i][x]+z+d[y][j]; if(v1<d[i][j]) d[i][j]=v1; }
                if(d[i][y]<INF && d[x][j]<INF){ long long v2=d[i][y]+z+d[x][j]; if(v2<d[i][j]) d[i][j]=v2; }
            }
        }
        long long s=0;
        for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) s+=d[i][j];
        cout<<s<<"\n";
    }
    return 0;
}
