#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N,M;
    while(scanf("%d %d",&N,&M)==2){
        vector<ll> A(N),B(M);
        for(int i=0;i<N;i++) scanf("%lld",&A[i]);
        for(int i=0;i<M;i++) scanf("%lld",&B[i]);
        ll D; scanf("%lld",&D);
        vector<ll> sa(1,0), sb(1,0);
        for(int i=0;i<N;i++){ int sz=sa.size(); for(int j=0;j<sz;j++) sa.push_back(sa[j]+A[i]); }
        for(int i=0;i<M;i++){ int sz=sb.size(); for(int j=0;j<sz;j++) sb.push_back(sb[j]+B[i]); }
        vector<ll> v; v.reserve(sa.size()*sb.size());
        for(size_t i=0;i<sa.size();i++) for(size_t j=0;j<sb.size();j++) v.push_back(sa[i]-sb[j]);
        sort(v.begin(),v.end());
        size_t j=0; size_t best=0; ll bs=0;
        for(size_t i=0;i<v.size();i++){
            if(j<i) j=i;
            while(j<v.size() && v[j]-v[i] <= D-1) j++;
            size_t cnt=j-i;
            if(cnt>best || (cnt==best && v[i]<bs)){ best=cnt; bs=v[i]; }
        }
        printf("%lld %lld %lu\n",bs,bs+D-1,(unsigned long)best);
    }
    return 0;
}
