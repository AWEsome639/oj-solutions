#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static string u128(unsigned long long v){ char buf[32]; sprintf(buf,"%llu",v); return string(buf); }
int main(){
    int T; if(scanf("%d",&T)!=1) return 1;
    string out;
    while(T--){
        unsigned long long N,K; scanf("%llu %llu",&N,&K);
        unsigned long long off=0, n=N, k=K;
        unsigned long long res;
        while(true){
            if(n==1ULL){ res=off+k; break; }
            if((n & (n-1ULL))==0ULL){
                res = off + ((k & 1ULL) ? k+1ULL : k-1ULL);
                break;
            }
            unsigned long long p=1ULL;
            while((p<<1) <= n) p<<=1;
            unsigned long long m=n-p;
            if(m==1ULL){
                if(k==1ULL) res=off+2ULL;
                else if(k==n) res=off+n-2ULL;
                else if(k==n-1ULL) res=off+n;
                else if(k&1ULL) res=off+k-2ULL;
                else res=off+k+2ULL;
                break;
            }
            if(k<=m){ n=m; continue; }
            if(k<=p){ res=off+k; break; }
            off+=p; k-=p; n=m;
        }
        out += u128(res); out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
