#include <cstdio>
#include <vector>
#include <algorithm>
int main(){
    while(1){
        int N;if(scanf("%d",&N)!=1)break;
        if(N==0)break;
        std::vector<std::vector<long long> > w(N+1,std::vector<long long>(N+1,0));
        for(int i=1;i<=N;i++)for(int j=1;j<=i;j++)scanf("%lld",&w[i][j]);
        const long long NEG=-(long long)4e18;
        std::vector<long long> prev(N+2,0),cur(N+2,NEG),suf(N+3,NEG);
        int cap=N;
        for(int u=1;u<=N;u++){
            int maxv=N-u+1;
            int upto=std::min(cap,maxv);
            suf[cap+1]=NEG;
            for(int h=cap;h>=0;h--)suf[h]=std::max(prev[h],suf[h+1]);
            for(int h=0;h<=N+1;h++)cur[h]=NEG;
            long long pre=0;
            for(int h=0;h<=upto;h++){
                if(h>0)pre+=w[u+h-1][u];
                cur[h]=(suf[h]==NEG)?NEG:(pre+suf[h]);
            }
            cap=upto;
            for(int h=0;h<=N+1;h++)prev[h]=cur[h];
        }
        long long best=0;
        for(int h=0;h<=N+1;h++)if(prev[h]>best)best=prev[h];
        printf("%lld\n",best);
    }
    return 0;
}
