#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 0;
    vector<long long> A(N+1);
    vector<int> cur(N);
    for(int i=1;i<=N;i++){ scanf("%lld",&A[i]); cur[i-1]=i; }
    while(cur.size()>1){
        vector<int> nxt;
        for(size_t b=0;b<cur.size();b+=K){
            size_t e=min(cur.size(),b+K);
            int best=cur[b];
            for(size_t t=b+1;t<e;t++) if(A[cur[t]]>A[best]) best=cur[t];
            nxt.push_back(best);
        }
        cur.swap(nxt);
    }
    printf("%d\n",cur[0]);
    return 0;
}
