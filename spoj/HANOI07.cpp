#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    struct Query { int N,H,M; };
    vector<Query> qs(T);
    map<int, vector<int>> byM;
    for(int i=0;i<T;i++){
        cin>>qs[i].N>>qs[i].H>>qs[i].M;
        byM[qs[i].M].push_back(i);
    }
    vector<long long> ans(T,0);
    for(auto &kv : byM){
        int M=kv.first;
        auto &ids=kv.second;
        int maxH=0;
        for(int id:ids) maxH=max(maxH,qs[id].H);
        int maxSum=M*maxH + maxH*(maxH-1)/2;
        int maxLevel=M+maxH+2;
        vector<vector<long long>> dp(maxLevel+1, vector<long long>(maxSum+1,0));
        dp[M][M]=1;
        for(int h=1; h<=maxH; h++){
            // prefix by total cubes (sum over all ending levels)
            vector<long long> pref(maxSum+1,0);
            for(int s=0;s<=maxSum;s++){
                long long tot=0;
                for(int lvl=1;lvl<=maxLevel;lvl++) tot += dp[lvl][s];
                pref[s]=tot + (s?pref[s-1]:0);
            }
            for(int id:ids) if(qs[id].H==h){
                int lim=min(qs[id].N, maxSum);
                ans[id] = (lim>=0 ? pref[lim] : 0);
            }
            if(h==maxH) break;
            vector<vector<long long>> ndp(maxLevel+1, vector<long long>(maxSum+1,0));
            for(int lvl=1; lvl<=maxLevel; lvl++){
                for(int s=0; s<=maxSum; s++){
                    long long cnt=dp[lvl][s];
                    if(!cnt) continue;
                    int nl=lvl+1;
                    if(nl<=maxLevel && s+nl<=maxSum) ndp[nl][s+nl]+=cnt;
                    if(lvl>1){
                        nl=lvl-1;
                        if(s+nl<=maxSum) ndp[nl][s+nl]+=cnt;
                    }
                }
            }
            dp.swap(ndp);
        }
    }
    for(int i=0;i<T;i++) cout<<ans[i]<<"\n";
    return 0;
}
