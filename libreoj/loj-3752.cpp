#include <bits/stdc++.h>
using namespace std;
const int MOD=1000003;

int popc(int x){ int r=0; while(x){r++;x&=x-1;} return r; }

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; cin>>T;
    vector<long long> fact(17), invfact(17);
    fact[0]=1;
    for(int i=1;i<=16;i++) fact[i]=fact[i-1]*i%MOD;
    auto pw=[&](long long a,long long b){long long r=1;while(b){if(b&1)r=r*a%MOD;a=a*a%MOD;b>>=1;}return r;};
    invfact[16]=pw(fact[16],MOD-2);
    for(int i=15;i>=0;i--) invfact[i]=invfact[i+1]*(i+1)%MOD;
    while(T--){
        int N,K; cin>>N>>K;
        vector<string> s(N);
        for(int i=0;i<N;i++) cin>>s[i];
        int L=s[0].size();
        vector<long long> F(N+1,0);
        for(int mask=1;mask<(1<<N);mask++){
            int cnt=popc(mask);
            long long g=1;
            for(int p=0;p<L&&g;p++){
                int ch=-1; bool ok=true;
                for(int i=0;i<N;i++) if(mask>>i&1){
                    char c=s[i][p];
                    if(c!='?'){
                        if(ch==-1) ch=c;
                        else if(ch!=c){ok=false;break;}
                    }
                }
                if(!ok){g=0;break;}
                g = g * (ch==-1?26:1) % MOD;
            }
            F[cnt]=(F[cnt]+g)%MOD;
        }
        auto C=[&](int j,int k)->long long{
            if(k<0||k>j) return 0;
            return fact[j]*invfact[k]%MOD*invfact[j-k]%MOD;
        };
        long long ans=0;
        for(int j=K;j<=N;j++){
            long long term=C(j,K)*F[j]%MOD;
            if((j-K)&1) ans=(ans-term+MOD)%MOD;
            else ans=(ans+term)%MOD;
        }
        cout<<ans<<"\n";
    }
    return 0;
}
// Time: O(2^N * N * L), Memory: O(N L)
