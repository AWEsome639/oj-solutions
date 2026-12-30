#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int M,N,K;
    if(scanf("%d %d %d",&M,&N,&K)!=3) return 0;
    vector<int> xs(K), ys(K), rs(K), bs(K);
    for(int i=0;i<K;i++) scanf("%d %d %d %d",&xs[i],&ys[i],&rs[i],&bs[i]);
    vector<int> diff(N+2,0);
    long long best=-1; long long cnt=0;
    int *d=&diff[0];
    for(int y=1;y<=M;y++){
        for(int i=0;i<=N+1;i++) d[i]=0;
        for(int k=0;k<K;k++){
            int dy=y-ys[k]; if(dy<0) dy=-dy;
            if(dy>rs[k]) continue;
            long long r2=(long long)rs[k]*rs[k];
            long long res=r2-(long long)dy*dy;
            if(res<0) res=0;
            int w=(int)sqrt((double)res);
            while((long long)(w+1)*(w+1)<=res) w++;
            while(w>0 && (long long)w*w>res) w--;
            int xl=xs[k]-w, xr=xs[k]+w;
            if(xl<1) xl=1; if(xr>N) xr=N;
            if(xl>xr) continue;
            d[xl]+=bs[k]; d[xr+1]-=bs[k];
        }
        int cur=0;
        for(int x=1;x<=N;x++){
            cur+=d[x];
            if(cur>best){ best=cur; cnt=1; }
            else if(cur==best) cnt++;
        }
    }
    printf("%lld\n%lld\n", best, cnt);
    return 0;
}
