#include <bits/stdc++.h>
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,M;
        if(scanf("%d %d",&N,&M)!=2) return 0;
        std::vector<long long> px(N),py(N);
        for(int i=0;i<N;i++) scanf("%lld %lld",&px[i],&py[i]);
        for(int j=0;j<M;j++){
            long long ax,ay,bx,by;
            scanf("%lld %lld %lld %lld",&ax,&ay,&bx,&by);
            long long lox=std::min(ax,bx), hix=std::max(ax,bx);
            long long loy=std::min(ay,by), hiy=std::max(ay,by);
            int cnt=0;
            for(int i=0;i<N;i++){
                long long cross=(bx-ax)*(py[i]-ay)-(by-ay)*(px[i]-ax);
                if(cross!=0) continue;
                if(px[i]<lox||px[i]>hix) continue;
                if(py[i]<loy||py[i]>hiy) continue;
                cnt++;
            }
            printf("%d\n",cnt);
        }
    }
    return 0;
}
