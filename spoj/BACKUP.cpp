#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char ibuf[1<<20];
static int ipos=0, ilen=0;
static inline int readInt(){
    if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; }
    while(ipos<ilen && (ibuf[ipos]<'0'||ibuf[ipos]>'9')){ ipos++; if(ipos>=ilen){ ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0; if(ilen<=0) return 0; } }
    long long x=0;
    while(true){
        while(ipos<ilen && ibuf[ipos]>='0' && ibuf[ipos]<='9'){ x=x*10+(ibuf[ipos]-'0'); ipos++; }
        if(ipos<ilen) break;
        ilen=(int)fread(ibuf,1,sizeof(ibuf),stdin); ipos=0;
        if(ilen<=0) break;
        if(ibuf[0]<'0'||ibuf[0]>'9') break;
    }
    return (int)x;
}
int main(){
    int T=readInt();
    string out;
    const ll INF = 4000000000000000000LL;
    while(T--){
        int n=readInt(), k=readInt();
        vector<ll> x(n);
        for(int i=0;i<n;i++) x[i]=readInt();
        int m=n-1;
        vector<ll> w(m+2, INF);
        vector<int> lft(m+2), rgt(m+2);
        vector<char> vis(m+2, 0);
        typedef pair<ll,int> P;
        priority_queue<P, vector<P>, greater<P>> pq;
        for(int i=1;i<=m;i++){
            w[i]=x[i]-x[i-1];
            lft[i]=i-1;
            rgt[i]=i+1;
            pq.push({w[i], i});
        }
        lft[0]=0; rgt[0]=(m>=1?1:0);
        lft[m+1]=(m>=1?m:0); rgt[m+1]=m+1;
        w[0]=INF; w[m+1]=INF;
        ll ans=0;
        for(int step=0; step<k; step++){
            while(true){
                P top=pq.top(); pq.pop();
                int p=top.second;
                if(vis[p] || top.first != w[p]) continue;
                ans += top.first;
                int l=lft[p], r=rgt[p];
                vis[l]=1; vis[r]=1;
                __int128 nv = (__int128)w[l] + w[r] - w[p];
                if(nv > INF) nv = INF;
                if(nv < -INF) nv = -INF;
                w[p]=(ll)nv;
                int ll2=lft[l];
                int rr2=rgt[r];
                rgt[ll2]=p;
                lft[p]=ll2;
                lft[rr2]=p;
                rgt[p]=rr2;
                pq.push({w[p], p});
                break;
            }
        }
        out += to_string(ans); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
