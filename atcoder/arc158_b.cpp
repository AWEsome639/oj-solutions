#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> x(N);
    for(auto &v:x) scanf("%lld",&v);
    vector<int> pos, neg;
    for(int i=0;i<N;i++){ if(x[i]>0) pos.push_back(i); else neg.push_back(i); }
    auto cmp=[&](int a,int b){ return x[a]<x[b]; };
    sort(pos.begin(),pos.end(),cmp);
    sort(neg.begin(),neg.end(),cmp);
    int K=8;
    set<int> cand;
    auto add=[&](vector<int>&v){
        if((int)v.size()<=2*K){ for(int i:v) cand.insert(i); }
        else { for(int i=0;i<K;i++) cand.insert(v[i]); for(int i=(int)v.size()-K;i<(int)v.size();i++) cand.insert(v[i]); }
    };
    add(pos); add(neg);
    vector<int> c(cand.begin(), cand.end());
    long double mn=1e100L, mx=-1e100L;
    int m=c.size();
    for(int i=0;i<m;i++) for(int j=i+1;j<m;j++) for(int k=j+1;k<m;k++){
        long double p=x[c[i]], q=x[c[j]], r=x[c[k]];
        long double v=(p+q+r)/(p*q*r);
        if(v<mn) mn=v;
        if(v>mx) mx=v;
    }
    printf("%.17Lg\n%.17Lg\n", mn, mx);
    return 0;
}
