#include <bits/stdc++.h>
using namespace std;
int n;
vector<long long> bit;
void upd(int i,long long v){ for(;i<=n;i+=i&(-i)) bit[i]+=v; }
long long qry(int i){ long long s=0; for(;i>0;i-=i&(-i)) s+=bit[i]; return s; }
int main(){
    scanf("%d",&n);
    vector<long long> A(n),B(n),Bs;
    for(int i=0;i<n;i++) scanf("%lld",&A[i]);
    for(int i=0;i<n;i++){ scanf("%lld",&B[i]); Bs.push_back(B[i]); }
    sort(Bs.begin(),Bs.end()); Bs.erase(unique(Bs.begin(),Bs.end()),Bs.end());
    int m=Bs.size();
    vector<int> rank_(n);
    for(int i=0;i<n;i++) rank_[i]=(int)(lower_bound(Bs.begin(),Bs.end(),B[i])-Bs.begin())+1;
    vector<int> ord(n); for(int i=0;i<n;i++) ord[i]=i;
    sort(ord.begin(),ord.end(),[&A](int x,int y){ return A[x]<A[y]; });
    bit.assign(m+2,0);
    // fenwick sized m
    auto upd2=[&](int i,long long v){ for(;i<=m;i+=i&(-i)) bit[i]+=v; };
    auto qry2=[&](int i){ long long s=0; for(;i>0;i-=i&(-i)) s+=bit[i]; return s; };
    long long ans=0, ins=0;
    size_t p=0;
    while(p<ord.size()){
        size_t q=p;
        long long a=A[ord[p]];
        while(q<ord.size() && A[ord[q]]==a) q++;
        for(size_t k=p;k<q;k++){ upd2(rank_[ord[k]],1); ins++; }
        for(size_t k=p;k<q;k++){
            int i=ord[k];
            long long less_ = qry2(rank_[i]-1);
            ans += ins - less_;
        }
        p=q;
    }
    printf("%lld\n",ans);
    return 0;
}
