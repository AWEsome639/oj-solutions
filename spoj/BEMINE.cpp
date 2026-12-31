#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long ull;
static ull mulmod(ull a,ull b,ull m){ return (unsigned __int128)a*b%m; }
static ull powmod(ull a,ull e,ull m){ ull r=1%m; a%=m; while(e){ if(e&1) r=mulmod(r,a,m); a=mulmod(a,a,m); e>>=1; } return r; }
static bool isPrime(ull n){
    if(n<2) return false;
    static const int sm[]={2,3,5,7,11,13,17,19,23,29,31,37};
    for(int i=0;i<12;i++){ if(n%(ull)sm[i]==0) return n==(ull)sm[i]; }
    ull d=n-1; int s=0; while(!(d&1)){ d>>=1; s++; }
    for(int i=0;i<12;i++){
        ull a=(ull)sm[i]%n; if(a==0) continue;
        ull x=powmod(a,d,n);
        if(x==1||x==n-1) continue;
        bool ok=false;
        for(int r=1;r<s;r++){ x=mulmod(x,x,n); if(x==n-1){ ok=true; break; } }
        if(!ok) return false;
    }
    return true;
}
int main(){
    vector<int> primes; primes.reserve(1300);
    { vector<char> c(10001,0); for(int i=2;i<=10000;i++) if(!c[i]){ primes.push_back(i); for(long long j=(long long)i*i;j<=10000;j+=i) c[(size_t)j]=1; } }
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int s; long long x; scanf("%d %lld",&s,&x);
        long long a,b;
        if(x%2==0){ a=x/2; b=x+1; } else { a=x; b=(x+1)/2; }
        long long mx=0;
        long long arr[2]={a,b};
        for(int k=0;k<2;k++){
            long long v=arr[k];
            if(v<2) continue;
            for(size_t i=0;i<primes.size()&&(long long)primes[i]*primes[i]<=v;i++){
                if(v%(long long)primes[i]==0){
                    if((long long)primes[i]>mx) mx=(long long)primes[i];
                    while(v%(long long)primes[i]==0) v/=primes[i];
                }
            }
            if(v>1&&v>mx) mx=v;
        }
        ull p=(ull)x+1;
        while(!isPrime(p)) p--;
        const char* ans;
        if(mx>(long long)p){ ans = (s==1)?"First":"Second"; }
        else if(mx<(long long)p){ ans = (s==1)?"Second":"First"; }
        else ans="Friends";
        printf("%s\n",ans);
    }
    return 0;
}
