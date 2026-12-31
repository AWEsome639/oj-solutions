#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
static char *_buf;static size_t _len,_pos;
static void initbuf(){size_t cap=1<<22,sz=0;_buf=(char*)malloc(cap);
    while(1){if(sz+4096>cap){cap*=2;_buf=(char*)realloc(_buf,cap);}
        size_t r=fread(_buf+sz,1,4096,stdin);if(r==0)break;sz+=r;}
    _len=sz;_pos=0;}
static bool rd(long long &out){while(_pos<_len){char c=_buf[_pos];if((c>='0'&&c<='9')||c=='-')break;_pos++;}
    if(_pos>=_len)return false;int sign=1;if(_buf[_pos]=='-'){sign=-1;_pos++;}
    long long v=0;while(_pos<_len){char c=_buf[_pos];if(c<'0'||c>'9')break;v=v*10+(c-'0');_pos++;}
    out=sign*v;return true;}
int main(){
    initbuf();
    std::vector<long long> y;
    while(1){
        long long n;
        if(!rd(n))break;
        if(n==0)break;
        y.assign(n,0);
        for(long long i=0;i<n;i++){long long x;rd(x);y[i]=x-(i+1);}
        std::sort(y.begin(),y.end());
        long long s=y[n/2];
        long long tot=0;
        for(long long i=0;i<n;i++){long long d=y[i]-s;if(d<0)d=-d;tot+=d;}
        printf("%lld\n",tot);
    }
    return 0;
}
