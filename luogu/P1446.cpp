#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int Sr,Sb,Sg,m,n;
ll P;
ll pw(ll a,ll e){ a%=P; ll r=1; while(e){ if(e&1) r=r*a%P; a=a*a%P; e>>=1; } return r; }
// 计算某置换的循环长度，并数出满足颜色数的固定染色数
ll countFixed(const vector<int>& perm){
    vector<char> vis(n+1,0);
    vector<int> lens;
    for(int i=1;i<=n;i++){
        if(vis[i]) continue;
        int c=0, cur=i;
        while(!vis[cur]){ vis[cur]=1; cur=perm[cur]; c++; }
        lens.push_back(c);
    }
    // dp[a][b]：红 a 个、蓝 b 个的方案数
    vector<vector<ll>> dp(Sr+1, vector<ll>(Sb+1,0));
    dp[0][0]=1;
    for(int L:lens){
        vector<vector<ll>> nd(Sr+1, vector<ll>(Sb+1,0));
        for(int a=0;a<=Sr;a++)for(int b=0;b<=Sb;b++){
            ll v=dp[a][b];
            if(!v) continue;
            // 绿
            nd[a][b]=(nd[a][b]+v)%P;
            // 红
            if(a+L<=Sr) nd[a+L][b]=(nd[a+L][b]+v)%P;
            // 蓝
            if(b+L<=Sb) nd[a][b+L]=(nd[a][b+L]+v)%P;
        }
        dp=nd;
    }
    return dp[Sr][Sb];
}
int main(){
    if(scanf("%d %d %d %d %lld",&Sr,&Sb,&Sg,&m,&P)!=5)return 0;
    n=Sr+Sb+Sg;
    ll sum=0;
    // 单位置换
    vector<int> id(n+1);
    for(int i=1;i<=n;i++) id[i]=i;
    sum=(sum+countFixed(id))%P;
    for(int t=0;t<m;t++){
        vector<int> p(n+1);
        for(int i=1;i<=n;i++){ if(scanf("%d",&p[i])!=1) return 0; }
        sum=(sum+countFixed(p))%P;
    }
    ll ans = sum * pw(m+1, P-2) % P;
    printf("%lld\n", ans);
    return 0;
}
