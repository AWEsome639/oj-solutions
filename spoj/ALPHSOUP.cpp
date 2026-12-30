#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll MOD=100000007LL;
const int N=360000;

static char buf[1<<25];
int blen=0,bpos=0;
inline int gc(){
    if(bpos==blen){ blen=(int)fread(buf,1,sizeof(buf),stdin); bpos=0; if(blen<=0) return -1; }
    return buf[bpos++];
}
inline bool readInt(long long &out){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9') && c!='-') c=gc();
    if(c==-1) return false;
    bool neg=false; if(c=='-'){ neg=true; c=gc(); }
    long long v=0;
    while(c>='0'&&c<='9'){ v=v*10+(c-'0'); c=gc(); }
    out = neg? -v : v;
    return true;
}

ll pw(ll b,ll e){ b%=MOD; ll r=1; while(e){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
ll inv(ll a){ return pw(a, MOD-2); }
long long gcdll(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a; }

int main(){
    vector<int> divs;
    for(int i=1;i<=N;i++) if(N%i==0) divs.push_back(i);
    vector<char> present(N,0);
    vector<int> mark(N,-1);
    vector<int> cnt(N+1,-1);
    int stamp=0;
    long long S,P;
    while(readInt(S) && readInt(P)){
        if(S==-1&&P==-1) break;
        int n=(int)P;
        vector<int> a(n);
        for(int i=0;i<n;i++){ long long v; readInt(v); a[i]=(int)v; present[a[i]]=1; }
        int g=N;
        for(int d : divs){
            if(n % (N/d) != 0) continue;
            if(!present[(a[0]+d)%N]) continue;
            bool ok=true;
            for(int i=0;i<n&&ok;i++) if(!present[(a[i]+d)%N]) ok=false;
            if(ok){ g=d; break; }
        }
        ll m=(ll)N/g;
        ll total=0;
        for(ll k=0;k<m;k++){
            long long t=(k*(long long)g)%N;
            long long h=gcdll(t,(long long)N);
            if(cnt[h]<0){
                stamp++;
                int c=0;
                for(int i=0;i<n;i++){ int r=(int)(a[i]%h); if(mark[r]!=stamp){ mark[r]=stamp; c++; } }
                cnt[h]=c;
            }
            total += pw(S,cnt[h]);
            if(total>= (ll)MOD*1000) total%=MOD;
        }
        total%=MOD;
        printf("%lld\n", total*inv(m)%MOD);
        for(int i=0;i<n;i++) present[a[i]]=0;
        for(ll k=0;k<m;k++){ long long t=(k*(long long)g)%N; cnt[gcdll(t,(long long)N)]=-1; }
    }
    return 0;
}
