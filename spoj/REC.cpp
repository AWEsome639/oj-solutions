#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
ll modstr(const char*s,ll M){
    ll r=0;
    for(const char*p=s;*p;p++){ if(*p>='0'&&*p<='9') r=(r*10+(*p-'0'))%M; }
    return r%M;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    static char sa[256], sb[256], sn[256];
    ll M;
    while(T--){
        if(scanf("%255s %255s %255s %lld",sa,sb,sn,&M)!=4) break;
        ll a=modstr(sa,M), b=modstr(sb,M);
        vector<int> bits; vector<int> dig;
        for(char*p=sn;*p;p++) if(*p>='0'&&*p<='9') dig.push_back(*p-'0');
        if(dig.empty()) dig.push_back(0);
        while(!(dig.size()==1 && dig[0]==0)){
            int rem=0; vector<int> nd;
            for(size_t i=0;i<dig.size();i++){ int cur=rem*10+dig[i]; nd.push_back(cur/2); rem=cur%2; }
            bits.push_back(rem);
            size_t s0=0; while(s0+1<nd.size() && nd[s0]==0) s0++;
            dig.assign(nd.begin()+s0, nd.end());
        }
        ll r00=1%M,r01=0,r10=0,r11=1%M;
        ll b00=a%M,b01=b%M,b10=0,b11=1%M;
        for(size_t i=0;i<bits.size();i++){
            if(bits[i]){
                ll x00=(r00*b00+r01*b10)%M, x01=(r00*b01+r01*b11)%M;
                ll x10=(r10*b00+r11*b10)%M, x11=(r10*b01+r11*b11)%M;
                r00=x00;r01=x01;r10=x10;r11=x11;
            }
            ll y00=(b00*b00+b01*b10)%M, y01=(b00*b01+b01*b11)%M;
            ll y10=(b10*b00+b11*b10)%M, y11=(b10*b01+b11*b11)%M;
            b00=y00;b01=y01;b10=y10;b11=y11;
        }
        printf("%lld\n", (r00+r01)%M);
    }
    return 0;
}
