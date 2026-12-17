#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int maxn=50005;
int n,Q;
long long a[maxn];
int st[maxn],ed[maxn],lft[maxn],rht[maxn];
int q1[maxn],q1h,q1t;
long long q2v[maxn]; int q2p[maxn]; int q2h,q2t;
static char ibuf[1<<20]; static int ipos,ilen;
inline int rd(){
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9') && ibuf[ipos]!='-') ++ipos;
    int sign=1;
    if(ibuf[ipos]=='-') sign=-1,++ipos;
    int x=0;
    while(ipos<ilen && ibuf[ipos]>='0'&&ibuf[ipos]<='9') x=x*10+ibuf[ipos]-'0',++ipos;
    return x*sign;
}
inline void ins(long long v,int p){
    while(q2h<q2t && q2v[q2t-1]<=v) --q2t;
    q2v[q2t]=v; q2p[q2t]=p; ++q2t;
}
inline void merge_g(int x,int y){
    int sy=st[y]; long long asy=a[sy]; int ex=ed[x];
    while(ex && asy>=a[ex]) ex=lft[ex];
    ed[x]=ex;
    if(!ex) return;
    lft[sy]=ex; rht[ex]=sy; st[y]=st[x];
}
int main(){
    freopen("query.in","r",stdin);
    freopen("query.out","w",stdout);
    ilen=fread(ibuf,1,sizeof(ibuf),stdin);
    n=rd();
    a[0]=0;
    for(int i=1;i<=n;i++) a[i]=a[i-1]+rd();
    Q=rd();
    string out; out.reserve(Q*22); char tmp[32];
    unordered_map<long long,unsigned long long> cache;
    cache.reserve(Q*2+1);
    while(Q--){
        int L=rd(),R=rd();
        long long ckey=((long long)L<<32)|(unsigned int)R;
        auto itc=cache.find(ckey);
        if(itc!=cache.end()){
            int len=snprintf(tmp,sizeof(tmp),"%llu\n",itc->second);
            out.append(tmp,len);
            continue;
        }
        q1h=q1t=0;q2h=q2t=0;
        ull ans=0;
        if(L==R){
            int m=n-L+1;
            int h=0,t=0;
            for(int i=1;i<=n;i++){
                if(i<=m){
                    long long v=a[i+L-1]-a[i-1];
                    while(h<t && q2v[t-1]<=v) --t;
                    q2v[t]=v; q2p[t]=i; ++t;
                }
                while(h<t && q2p[h]<i-L+1) ++h;
                long long res=q2v[h];
                ans ^= (ull)i*(ull)res;
            }
            cache.emplace(ckey,ans);
            int len=snprintf(tmp,sizeof(tmp),"%llu\n",ans);
            out.append(tmp,len);
            continue;
        }
        long long mx=a[R]; int lst=R; st[1]=ed[1]=R; lft[R]=0; rht[R]=n+1;
        for(int i=R-1;i>=L;--i) if(a[i]>mx){ mx=a[i]; lft[lst]=i; rht[i]=lst; lft[i]=0; st[1]=i; lst=i; }
        q1[q1t++]=1;
        {
            int id=q1[q1h];
            long long res=a[st[id]]-a[id-1];
            ans=(ull)res;
        }
        if(L==1){
            for(int i=2;i<=n;i++){
                st[i]=0;
                while(q1h<q1t){
                    int id=q1[q1h], p=st[id];
                    if(p<i){
                        do { p=rht[p]; } while(p<=n && p<i);
                    }
                    if(p<=n){ st[id]=p; lft[p]=0; break; }
                    ++q1h;
                }
                if(i+R-1<=n){
                    int p=i+R-1;
                    st[i]=ed[i]=p; lft[p]=0; rht[p]=n+1;
                } else if(q1h<q1t && a[i-1]<=a[q1[q1t-1]-1]){
                    st[i]=st[q1[q1t-1]]; ed[i]=ed[q1[q1t-1]]; --q1t;
                }
                if(st[i]){
                    long long wi=a[i-1];
                    while(q1h<q1t && wi<=a[q1[q1t-1]-1]){
                        merge_g(q1[q1t-1],i); --q1t;
                    }
                    long long val=a[st[i]]-wi;
                    while(q1h<q1t){
                        int id=q1[q1t-1];
                        long long ww=a[id-1];
                        int p=ed[id];
                        while(p && val>a[p]-ww) p=lft[p];
                        if(p){ ed[id]=p; rht[p]=n+1; break; }
                        --q1t;
                    }
                    q1[q1t++]=i;
                }
                int id=q1[q1h];
                long long res=a[st[id]]-a[id-1];
                ans ^= (ull)i*(ull)res;
            }
        } else {
        for(int i=2;i<=n;i++){
            st[i]=0;
            int lim=i+L-1;
            while(q1h<q1t){
                int id=q1[q1h], p=st[id];
                long long ww=a[id-1];
                if(p<lim){
                    int first=1;
                    do {
                        long long v=a[p]-ww;
                        if(first){ while(q2h<q2t && q2v[q2t-1]<=v) --q2t; first=0; }
                        q2v[q2t]=v; q2p[q2t]=p; ++q2t;
                        p=rht[p];
                    } while(p<=n && p<lim);
                }
                if(p<=n){ st[id]=p; lft[p]=0; break; }
                ++q1h;
            }
            while(q2h<q2t && q2p[q2h]<i) ++q2h;
            long long wi=a[i-1];
            if(i+R-1<=n){
                int p=i+R-1;
                st[i]=ed[i]=p; lft[p]=0; rht[p]=n+1;
            } else if(q1h<q1t && wi<=a[q1[q1t-1]-1]){
                st[i]=st[q1[q1t-1]]; ed[i]=ed[q1[q1t-1]]; --q1t;
            }
            if(st[i]){
                while(q1h<q1t && wi<=a[q1[q1t-1]-1]){
                    merge_g(q1[q1t-1],i); --q1t;
                }
                long long val=a[st[i]]-wi;
                while(q1h<q1t){
                    int id=q1[q1t-1];
                    long long ww=a[id-1];
                    int p=ed[id];
                    while(p && val>a[p]-ww) p=lft[p];
                    if(p){ ed[id]=p; rht[p]=n+1; break; }
                    --q1t;
                }
                q1[q1t++]=i;
            }
            long long res;
            if(q1h<q1t){ int id=q1[q1h]; res=a[st[id]]-a[id-1]; }
            else res=LLONG_MIN;
            if(q2h<q2t && q2v[q2h]>res) res=q2v[q2h];
            ans ^= (ull)i*(ull)res;
        }
        }
        cache.emplace(ckey,ans);
        int len=snprintf(tmp,sizeof(tmp),"%llu\n",ans);
        out.append(tmp,len);
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
