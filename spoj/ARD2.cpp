#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=123456789;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(int &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v;return true;}
int main(){
    int t;if(!readint(t))return 0;
    vector<int> qs(t);int mx=0;
    for(int i=0;i<t;i++){readint(qs[i]);if(qs[i]>mx)mx=qs[i];}
    int LIM=100001000;
    if(mx>5761455) LIM=100001000;
    vector<bool> comp(LIM+1,false);
    for(int i=2;(long long)i*i<=LIM;i++)if(!comp[i])for(long long j=(long long)i*i;j<=LIM;j+=i)comp[(size_t)j]=true;
    vector<int> primes;primes.reserve(mx+1);
    for(int i=2;i<=LIM && (int)primes.size()<mx;i++)if(!comp[i])primes.push_back(i);
    vector<int> fib(mx+1);
    if(mx>=0)fib[0]=0;
    if(mx>=1)fib[1]=1%MOD;
    for(int i=2;i<=mx;i++){int v=fib[i-1]+fib[i-2];if(v>=MOD)v-=MOD;fib[i]=v;}
    string out;out.reserve((size_t)t*24);char buf[32];
    for(int i=0;i<t;i++){
        int n=qs[i];
        ll A=fib[n-1];
        ll B=primes[n-1];
        ll d=A-B;if(d<0)d=-d;
        ll s=A+B;
        int l=sprintf(buf,"%lld %lld\n",d,s);
        out.append(buf,l);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
