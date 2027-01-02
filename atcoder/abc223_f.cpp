#include <bits/stdc++.h>
using namespace std;
struct Seg{
    int n; vector<int> sum, mn;
    void init(string& s){
        int len=s.size(); n=1; while(n<len) n*=2;
        sum.assign(2*n,0); mn.assign(2*n,0);
        for(int i=0;i<len;i++){ int v = s[i]=='(' ? 1 : -1; sum[n+i]=v; mn[n+i]=v; }
        for(int i=len;i<n;i++){ sum[n+i]=0; mn[n+i]=0; } // padding neutral: prefix min 0
        for(int i=n-1;i>=1;i--){
            sum[i]=sum[2*i]+sum[2*i+1];
            mn[i]=min(mn[2*i], sum[2*i]+mn[2*i+1]);
        }
    }
    void upd(int p,int v){
        int i=n+p; sum[i]=v; mn[i]=v; i/=2;
        while(i>=1){ sum[i]=sum[2*i]+sum[2*i+1]; mn[i]=min(mn[2*i],sum[2*i]+mn[2*i+1]); i/=2; }
    }
    // returns {sum, minprefix}
    pair<int,int> qr(int l,int r,int i,int nl,int nr){
        if(r<=nl||nr<=l) return {0,0};
        if(l<=nl&&nr<=r) return {sum[i],mn[i]};
        int mid=(nl+nr)/2;
        pair<int,int> L=qr(l,r,2*i,nl,mid), R=qr(l,r,2*i+1,mid,nr);
        return {L.first+R.first, min(L.second, L.first+R.second)};
    }
};
int main(){
    int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    static char buf[200005]; scanf("%s",buf);
    string s(buf);
    Seg seg; seg.init(s);
    while(Q--){
        int t,l,r; scanf("%d %d %d",&t,&l,&r); --l;
        if(t==1){
            int rr=r-1;
            if(l==rr) continue;
            char a=s[l], b=s[rr];
            s[l]=b; s[rr]=a;
            seg.upd(l, s[l]=='('?1:-1);
            seg.upd(rr, s[rr]=='('?1:-1);
        } else {
            int rr=r;
            pair<int,int> res=seg.qr(l,rr,1,0,seg.n);
            if(res.first==0 && res.second>=0) puts("Yes"); else puts("No");
        }
    }
    return 0;
}
