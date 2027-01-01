#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        ll N; scanf("%lld",&N);
        if(N==2 || N==3 || N==5){ printf("No\n"); continue; }
        vector<int> v;
        if(N==1){
            printf("Yes\n1\n"); continue;
        }
        if(N%3==1){ for(int i=0;i<4;i++) v.push_back(2); }
        else if(N%3==0){ v={2,2,2,3,3,6}; }
        else { v={2,2,3,3,6,3,3,6}; }
        ll splits = (N - (ll)v.size())/3;
        // 每次把最小的分母 k 拆成 4 个 2k，元素数 +3，总和不变
        map<int,ll> cnt;
        for(int x: v) cnt[x]++;
        for(ll s=0;s<splits;s++){
            auto it=cnt.begin();
            int k=it->first;
            cnt[k]--;
            if(cnt[k]==0) cnt.erase(k);
            cnt[2*k]+=4;
        }
        printf("Yes\n");
        bool first=true;
        for(auto &p: cnt){
            for(ll c=0;c<p.second;c++){
                if(!first) printf(" "); first=false;
                printf("%d", p.first);
            }
        }
        printf("\n");
    }
    return 0;
}
