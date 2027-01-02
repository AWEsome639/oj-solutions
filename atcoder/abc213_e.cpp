#include <bits/stdc++.h>
using namespace std;
int main(){
    int H,W;
    if(scanf("%d %d",&H,&W)!=2) return 0;
    vector<string> S(H);
    for(int i=0;i<H;i++){ char buf[512]; if(scanf("%s",buf)!=1) return 0; S[i]=string(buf); }
    const int INF=1e9;
    vector<int> dist((size_t)H*W, INF);
    deque<int> dq;
    dist[0]=0; dq.push_back(0);
    int di[25], dj[25], cost[25], m=0;
    for(int a=-2;a<=2;a++) for(int b=-2;b<=2;b++){
        if(a==0&&b==0) continue;
        int aa=abs(a), bb=abs(b);
        int c;
        if(aa+bb==1) c=0;
        else if((aa<=1&&bb<=2)||(aa<=2&&bb<=1)) c=1;
        else continue;
        di[m]=a; dj[m]=b; cost[m]=c; m++;
    }
    while(!dq.empty()){
        int id=dq.front(); dq.pop_front();
        int i=id/W, j=id%W;
        int d=dist[id];
        for(int k=0;k<m;k++){
            int ni=i+di[k], nj=j+dj[k];
            if(ni<0||ni>=H||nj<0||nj>=W) continue;
            int nc = cost[k];
            if(nc==0 && S[ni][nj]=='#') continue;
            int nid=ni*W+nj;
            int nd=d+nc;
            if(nd<dist[nid]){
                dist[nid]=nd;
                if(nc==0) dq.push_front(nid); else dq.push_back(nid);
            }
        }
    }
    printf("%d\n",dist[(size_t)(H-1)*W+(W-1)]);
    return 0;
}
