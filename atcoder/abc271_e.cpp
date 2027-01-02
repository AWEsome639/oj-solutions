#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M,K;
    if(scanf("%d %d %d",&N,&M,&K)!=3) return 0;
    vector<int> A(M+1), B(M+1);
    vector<long long> C(M+1);
    for(int i=1;i<=M;i++){ int a,b; long long c; scanf("%d %d %lld",&a,&b,&c); A[i]=a; B[i]=b; C[i]=c; }
    const long long INF = (long long)4e18;
    vector<long long> d(N+1, INF);
    d[1]=0;
    for(int i=0;i<K;i++){
        int e; scanf("%d",&e);
        int a=A[e], b=B[e];
        if(d[a]<INF){
            long long nd = d[a]+C[e];
            if(nd<d[b]) d[b]=nd;
        }
    }
    if(d[N]>=INF) printf("-1\n"); else printf("%lld\n",d[N]);
    return 0;
}
