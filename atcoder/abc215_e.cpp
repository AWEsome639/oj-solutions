#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    char buf[1005];
    if(scanf("%s",buf)!=1) return 0;
    string S(buf);
    int MASKS=1<<10;
    vector<long long> dp((size_t)MASKS*10, 0), ndp((size_t)MASKS*10, 0);
    for(int i=0;i<N;i++){
        int c=S[i]-'A';
        ndp = dp;
        for(int mask=0;mask<MASKS;mask++){
            for(int last=0;last<10;last++){
                long long val = dp[(size_t)mask*10+last];
                if(!val) continue;
                if(last==c){
                    long long &t = ndp[(size_t)mask*10+last];
                    t = (t+val)%MOD;
                } else if(!((mask>>c)&1)){
                    int nm = mask|(1<<c);
                    long long &t = ndp[(size_t)nm*10+c];
                    t = (t+val)%MOD;
                }
            }
        }
        long long &t = ndp[(size_t)(1<<c)*10+c];
        t = (t+1)%MOD;
        dp.swap(ndp);
    }
    long long ans=0;
    for(size_t k=0;k<dp.size();k++){ ans+=dp[k]; if(ans>=MOD) ans-=MOD; }
    printf("%lld\n",ans%MOD);
    return 0;
}
