#include <bits/stdc++.h>
using namespace std;
struct DSU{
    vector<int> p;
    DSU(int n):p(n){ for(int i=0;i<n;i++) p[i]=i; }
    int find(int x){ while(p[x]!=x){ p[x]=p[p[x]]; x=p[x]; } return x; }
    bool uni(int a,int b){ a=find(a); b=find(b); if(a==b) return false; p[a]=b; return true; }
};
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> x(N), y(N);
    for(int i=0;i<N;i++) scanf("%lld %lld",&x[i],&y[i]);
    vector<int> ix(N), iy(N);
    for(int i=0;i<N;i++) ix[i]=iy[i]=i;
    sort(ix.begin(), ix.end(), [&](int a,int b){ return x[a]<x[b]; });
    sort(iy.begin(), iy.end(), [&](int a,int b){ return y[a]<y[b]; });
    vector<tuple<long long,int,int>> es;
    es.reserve(2*(N-1));
    for(int t=0;t+1<N;t++){
        int a=ix[t], b=ix[t+1];
        es.push_back({min(llabs(x[a]-x[b]), llabs(y[a]-y[b])), a, b});
        a=iy[t]; b=iy[t+1];
        es.push_back({min(llabs(x[a]-x[b]), llabs(y[a]-y[b])), a, b});
    }
    sort(es.begin(), es.end());
    DSU dsu(N); long long ans=0;
    for(auto &e:es){ long long w; int a,b; tie(w,a,b)=e; if(dsu.uni(a,b)) ans+=w; }
    printf("%lld\n", ans);
    return 0;
}
