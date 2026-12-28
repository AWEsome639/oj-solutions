#include <bits/stdc++.h>
using namespace std;
const int INF=1e9;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int N,K,B;
        cin>>N>>K>>B;
        vector<pair<int,int>> cows(N);
        for(int i=0;i<N;i++) cin>>cows[i].first>>cows[i].second;
        sort(cows.begin(),cows.end(),[](const auto&a,const auto&b){
            if(a.second!=b.second) return a.second<b.second;
            return a.first<b.first;
        });
        vector<int> cols, masks;
        for(int i=0;i<N;){
            int col=cows[i].second, mask=0;
            while(i<N && cows[i].second==col){
                mask |= (cows[i].first==1?1:2);
                i++;
            }
            cols.push_back(col); masks.push_back(mask);
        }
        int M=cols.size();
        // modes: 0 none, 1 row1 single, 2 row2 single, 3 two singles, 4 height2
        auto coverMask=[](int m)->int{
            if(m==1) return 1;
            if(m==2) return 2;
            if(m==3) return 3;
            if(m==4) return 3;
            return 0;
        };
        auto singleMask=[](int m)->int{
            if(m==1) return 1;
            if(m==2) return 2;
            if(m==3) return 3;
            return 0;
        };
        vector<array<int,5>> dp(K+1), ndp(K+1);
        for(int k=0;k<=K;k++) for(int m=0;m<5;m++) dp[k][m]=INF;
        dp[0][0]=0;
        for(int j=0;j<M;j++){
            int d=(j==0?0:cols[j]-cols[j-1]);
            int need=masks[j];
            for(int k=0;k<=K;k++) for(int m=0;m<5;m++) ndp[k][m]=INF;
            for(int k=0;k<=K;k++){
                for(int pm=0;pm<5;pm++){
                    int cur=dp[k][pm];
                    if(cur>=INF) continue;
                    for(int nm=1;nm<=4;nm++){
                        if((coverMask(nm)&need)!=need) continue;
                        if(nm==4){
                            if(pm==4){
                                // continue height2: gap 2d, no new barn
                                int v=cur+2*d;
                                if(v<ndp[k][4]) ndp[k][4]=v;
                                // restart height2 at col j: old ends, +1 barn, +2 cells
                                if(k+1<=K){
                                    v=cur+2;
                                    if(v<ndp[k+1][4]) ndp[k+1][4]=v;
                                }
                            } else {
                                // start new height2, old singles end
                                if(k+1<=K){
                                    int v=cur+2;
                                    if(v<ndp[k+1][4]) ndp[k+1][4]=v;
                                }
                            }
                        } else {
                            int tmask=singleMask(nm);
                            int pmask=(pm==4?0:singleMask(pm));
                            int elig=pmask & tmask;
                            // enumerate subset of eligible barns to continue
                            for(int sub=elig;; sub=(sub-1)&elig){
                                int cont=__builtin_popcount((unsigned)sub);
                                int tm=tmask;
                                int newRows=__builtin_popcount((unsigned)(tm & ~sub));
                                int nk=k+newRows;
                                if(nk<=K){
                                    int v=cur + d*cont + newRows; // each new single pays 1 cell
                                    if(v<ndp[nk][nm]) ndp[nk][nm]=v;
                                }
                                if(sub==0) break;
                            }
                        }
                    }
                }
            }
            dp.swap(ndp);
        }
        int ans=INF;
        for(int k=0;k<=K;k++) for(int m=1;m<=4;m++) ans=min(ans,dp[k][m]);
        cout<<ans<<"\n";
    }
    return 0;
}
