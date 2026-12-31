#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
static char *_buf;
static size_t _len,_pos;
static void initbuf(){
    size_t cap=1<<22,sz=0;
    _buf=(char*)malloc(cap);
    while(1){
        if(sz+4096>cap){cap*=2;_buf=(char*)realloc(_buf,cap);}
        size_t r=fread(_buf+sz,1,4096,stdin);
        if(r==0)break;
        sz+=r;
    }
    _len=sz;_pos=0;
}
static bool readInt(long long &out){
    while(_pos<_len){char c=_buf[_pos];if((c>='0'&&c<='9')||c=='-')break;_pos++;}
    if(_pos>=_len)return false;
    int sign=1;
    if(_buf[_pos]=='-'){sign=-1;_pos++;}
    long long v=0;
    while(_pos<_len){char c=_buf[_pos];if(c<'0'||c>'9')break;v=v*10+(c-'0');_pos++;}
    out=v*sign;return true;
}
int main(){
    initbuf();
    long long T;
    if(!readInt(T))return 0;
    std::vector<long long> a,tails;
    for(long long tc=0;tc<T;tc++){
        long long n;readInt(n);
        a.assign(n,0);
        for(long long i=0;i<n;i++)readInt(a[i]);
        long long L;readInt(L);
        tails.clear();tails.reserve(n);
        long long ans=-1;
        for(long long i=0;i<n;i++){
            size_t p=std::lower_bound(tails.begin(),tails.end(),a[i])-tails.begin();
            if(p==tails.size())tails.push_back(a[i]);else tails[p]=a[i];
            long long len=(long long)p+1;
            if(len>=L){ if(ans<0||a[i]<ans)ans=a[i]; }
        }
        printf("%lld\n",ans);
    }
    return 0;
}
