#include <bits/stdc++.h>
int main(){
    long long N, K;
    if(scanf("%lld %lld",&N,&K)!=2) return 0;
    if(2*K > N){ printf("-1\n"); return 0; }
    std::set<long long> unused;
    for(long long v=1; v<=N; v++) unused.insert(v);
    std::vector<long long> ans;
    ans.reserve(N);
    for(long long i=1;i<=N;i++){
        long long pick=-1;
        if(i+K <= N && i > N-2*K){
            pick = i+K;                 // deadline: i+K must be placed now
        } else {
            auto it = unused.begin();
            if(it != unused.end() && *it <= i-K){ pick = *it; }
            else if(i+K <= N){ pick = i+K; }
        }
        if(pick<0){ printf("-1\n"); return 0; }
        unused.erase(pick);
        ans.push_back(pick);
    }
    for(size_t idx=0; idx<ans.size(); idx++) printf("%lld%c", ans[idx], idx+1==ans.size()?'\n':' ');
    return 0;
}
