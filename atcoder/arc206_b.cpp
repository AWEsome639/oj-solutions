#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> P(N),C(N);
    for(int i=0;i<N;i++) scanf("%d",&P[i]);
    for(int i=0;i<N;i++) scanf("%d",&C[i]);
    vector<vector<int>> groups((size_t)N+1);
    for(int i=0;i<N;i++) groups[C[i]].push_back(P[i]);
    long long ans=0;
    for(int c=1;c<=N;c++){
        if(groups[c].empty()) continue;
        vector<int> tail;
        for(int v: groups[c]){
            vector<int>::iterator it=lower_bound(tail.begin(),tail.end(),v);
            if(it==tail.end()) tail.push_back(v); else *it=v;
        }
        long long bad=(long long)groups[c].size()-(long long)tail.size();
        ans+=bad*(long long)c;
    }
    printf("%lld\n",ans);
    return 0;
}
