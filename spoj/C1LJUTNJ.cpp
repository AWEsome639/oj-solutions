#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
typedef unsigned long long ull;
typedef __int128 i128;
static char *_buf;static size_t _len,_pos;
static void initbuf(){size_t cap=1<<20,sz=0;_buf=(char*)malloc(cap);std::vector<char> tmp;
    while(1){if(sz+4096>cap){cap*=2;_buf=(char*)realloc(_buf,cap);}
        size_t r=fread(_buf+sz,1,4096,stdin);if(r==0)break;sz+=r;}
    _len=sz;_pos=0;}
static bool rd(long long &out){while(_pos<_len){char c=_buf[_pos];if((c>='0'&&c<='9')||c=='-')break;_pos++;}
    if(_pos>=_len)return false;int sign=1;if(_buf[_pos]=='-'){sign=-1;_pos++;}
    long long v=0;while(_pos<_len){char c=_buf[_pos];if(c<'0'||c>'9')break;v=v*10+(c-'0');_pos++;}
    out=sign*v;return true;}
static void pr(i128 v){
    unsigned long long u=(unsigned long long)(v & ((( (i128)1)<<64)-1));
    printf("%llu\n",u);
}
int main(){
    initbuf();
    while(1){
    long long M,N;
    if(!rd(M))break;
    if(!rd(N))break;
    std::vector<long long> d(N);
    for(long long i=0;i<N;i++)rd(d[i]);
    std::sort(d.begin(),d.end());
    i128 tot=0;for(long long i=0;i<N;i++)tot+=(i128)d[i];
    if(tot<=(i128)M){putchar('0');putchar('\n');continue;}
    std::vector<i128> preSq(N+1,0);
    for(long long i=0;i<N;i++){i128 v=d[i];preSq[i+1]=preSq[i]+v*v;}
    /* need(x) = sum max(0, d_i - x) */
    auto need=[&](long long x)->i128{
        long long p=std::upper_bound(d.begin(),d.end(),x)-d.begin(); /* d[p..] > x */
        i128 s=0;for(long long i=p;i<N;i++)s+=(i128)d[i]-(i128)x;return s;};
    long long lo=0,hi=d[N-1]+1;
    /* smallest x with need(x) <= M */
    while(lo<hi){long long mid=(lo+hi)/2;if(need(mid)<=M)hi=mid;else lo=mid+1;}
    long long x=lo;
    long long q=std::upper_bound(d.begin(),d.end(),x)-d.begin(); /* count d_i <= x */
    long long pLow=std::lower_bound(d.begin(),d.end(),x)-d.begin(); /* count d_i < x */
    i128 needX=0;for(long long i=q;i<N;i++)needX+=(i128)d[i]-(i128)x;
    long long eq=q-pLow, k=N-q;
    i128 r=(i128)M-needX;
    i128 cost=preSq[pLow];
    {
        i128 xx=x;
        long long qq=eq+k;
        i128 rr2=r; if(rr2>(i128)qq)rr2=(i128)qq;
        cost+=((i128)qq-rr2)*xx*xx+rr2*(xx-1)*(xx-1);
    }
    pr(cost);
    }
    return 0;
}
