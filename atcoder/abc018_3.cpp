#include <bits/stdc++.h>
using namespace std;
int main(){
    int R,C,K; if(scanf("%d %d %d",&R,&C,&K)!=3) return 0;
    vector<string> s(R);
    for(int i=0;i<R;i++){ char buf[600]; scanf("%s",buf); s[i]=buf; }
    int SU=R+C+2, SV=R+C+2; // u=i+j in [1,R+C-1]? use offset
    // u = i+j (0..R+C-1), v = i-j + (C-1) (0..R+C-2)
    vector<vector<int>> ps(SU+1, vector<int>(SV+1,0));
    for(int i=0;i<R;i++) for(int j=0;j<C;j++){
        int u=i+j, v=i-j+(C-1);
        int black = (s[i][j]=='x'||s[i][j]=='#')?1:0;
        ps[u+1][v+1]+=black;
    }
    for(int u=1;u<=SU;u++) for(int v=1;v<=SV;v++)
        ps[u][v]+=ps[u-1][v]+ps[u][v-1]-ps[u-1][v-1];
    long long ans=0;
    for(int x=K-1;x<=R-K;x++) for(int y=K-1;y<=C-K;y++){
        int u0=x+y, v0=x-y+(C-1);
        int rad=K-1;
        int u1=u0-rad, u2=u0+rad, v1=v0-rad, v2=v0+rad;
        if(u1<0||v1<0||u2>=SU||v2>=SV) continue;
        if(u1>u2||v1>v2) continue;
        int cnt = ps[u2+1][v2+1]-ps[u1][v2+1]-ps[u2+1][v1]+ps[u1][v1];
        if(cnt==0) ans++;
    }
    printf("%lld\n",ans);
    return 0;
}
