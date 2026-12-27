#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int gc(){
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return -1; }
    return ibuf[ipos++];
}
static inline ll readLL(){
    int c=gc();
    while(c!=-1 && c!='-' && (c<'0'||c>'9')) c=gc();
    if(c==-1) return 0;
    int sign=1;
    if(c=='-'){ sign=-1; c=gc(); }
    ll x=0;
    while(c>='0' && c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return x*sign;
}
int main(){
    int N=(int)readLL(), Q=(int)readLL();
    if(N<=0) return 0;
    vector<ll> a(N);
    int B=max(1,(int)sqrt((double)N)+1);
    int nb=(N+B-1)/B;
    vector<vector<ll>> blk(nb);
    for(int i=0;i<N;i++){
        a[i]=readLL();
        blk[i/B].push_back(a[i]);
    }
    for(int b=0;b<nb;b++) sort(blk[b].begin(), blk[b].end());
    string out;
    out.reserve((size_t)Q*8);
    for(int qi=0; qi<Q; qi++){
        int c=gc();
        while(c!=-1 && c!='M' && c!='C') c=gc();
        if(c==-1) break;
        if(c=='M'){
            int idx=(int)readLL()-1;
            ll X=readLL();
            int b=idx/B;
            auto &v=blk[b];
            auto it=lower_bound(v.begin(), v.end(), a[idx]);
            if(it!=v.end() && *it==a[idx]) v.erase(it);
            auto it2=lower_bound(v.begin(), v.end(), X);
            v.insert(it2, X);
            a[idx]=X;
        } else {
            int l=(int)readLL()-1, r=(int)readLL()-1;
            ll X=readLL();
            int bl=l/B, br=r/B;
            long long ans=0;
            if(bl==br){
                for(int i=l;i<=r;i++) if(a[i]<=X) ans++;
            } else {
                int endL=min(N,(bl+1)*B);
                for(int i=l;i<endL;i++) if(a[i]<=X) ans++;
                for(int b=bl+1;b<br;b++) ans += upper_bound(blk[b].begin(), blk[b].end(), X) - blk[b].begin();
                for(int i=br*B;i<=r;i++) if(a[i]<=X) ans++;
            }
            out += to_string(ans);
            out += '\n';
        }
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
