#include <bits/stdc++.h>
using namespace std;
int m;
vector<int> bit;
void upd(int i,int v){ for(;i<=m;i+=i&-i) bit[i]=max(bit[i],v); }
int qr(int i){ int r=0; for(;i>0;i-=i&-i) r=max(r,bit[i]); return r; }
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N; scanf("%d",&N);
        vector<long long> A(N);
        vector<long long> cs;
        for(int i=0;i<N;i++){ scanf("%lld",&A[i]); cs.push_back(A[i]); }
        sort(cs.begin(),cs.end()); cs.erase(unique(cs.begin(),cs.end()),cs.end());
        m=cs.size();
        vector<int> f(N,0), g(N,0);
        bit.assign(m+1,0);
        for(int i=0;i<N;i++){
            int p=int(lower_bound(cs.begin(),cs.end(),A[i])-cs.begin())+1;
            f[i]=qr(p-1)+1;
            upd(p,f[i]);
        }
        int L=0; for(int i=0;i<N;i++) L=max(L,f[i]);
        bit.assign(m+1,0);
        for(int i=N-1;i>=0;i--){
            int p=int(lower_bound(cs.begin(),cs.end(),A[i])-cs.begin())+1;
            int q=m-p+1;
            g[i]=qr(q-1)+1;
            upd(q,g[i]);
        }
        vector<int> res;
        for(int i=0;i<N;i++) if(f[i]+g[i]-1==L) res.push_back(i+1);
        printf("%d\n",(int)res.size());
        for(size_t k=0;k<res.size();k++) printf("%s%d",k?" ":"",res[k]);
        printf("\n");
    }
    return 0;
}
