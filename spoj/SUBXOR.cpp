#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int N,K;
        scanf("%d %d",&N,&K);
        vector<array<int,2>> ch;
        vector<int> cnt;
        ch.reserve((size_t)(N+2)*22);
        cnt.reserve((size_t)(N+2)*22);
        ch.push_back({-1,-1}); cnt.push_back(0);
        auto newnode=[&](){ ch.push_back({-1,-1}); cnt.push_back(0); return (int)ch.size()-1; };
        auto insert=[&](int v){
            int u=0; cnt[u]++;
            for(int b=20;b>=0;b--){
                int bit=(v>>b)&1;
                if(ch[u][bit]==-1){ ch[u][bit]=newnode(); }
                u=ch[u][bit]; cnt[u]++;
            }
        };
        auto query=[&](int v,int k)->long long{
            long long res=0; int u=0;
            for(int b=20;b>=0 && u!=-1;b--){
                int vb=(v>>b)&1, kb=(k>>b)&1;
                if(kb==1){
                    int same=ch[u][vb];
                    if(same!=-1) res+=cnt[same];
                    u=ch[u][vb^1];
                } else {
                    u=ch[u][vb];
                }
            }
            return res;
        };
        insert(0);
        int cur=0; long long ans=0;
        for(int i=0;i<N;i++){
            int x; scanf("%d",&x);
            cur^=x;
            ans+=query(cur,K);
            insert(cur);
        }
        printf("%lld\n",ans);
    }
    return 0;
}
