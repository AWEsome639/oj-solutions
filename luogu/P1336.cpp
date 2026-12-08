#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
typedef __int128 lll;
lll pw(ll base,int e){ lll r=1; for(int i=0;i<e;i++) r*=base; return r; }
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<ll> a(m); vector<int> b(m);
    for(int i=0;i<m;i++){ if(scanf("%lld %d",&a[i],&b[i])!=2) return 0; }
    const lll INF=(lll)1<<120;
    // dp[i]：已写 i 篇论文的最小时间
    // 分组背包：外层课题，内层论文数 i（倒序），枚举本课题一次写 k 篇
    vector<lll> dp(n+1, INF);
    dp[0]=0;
    for(int t=0;t<m;t++){
        vector<lll> nd=dp;   // 该课题写 0 篇
        for(int i=0;i<=n;i++){
            if(dp[i]>=INF) continue;
            // 在本课题上一共写 k 篇（一次计费）
            for(int k=1;i+k<=n;k++){
                lll cost=dp[i] + (lll)a[t]*pw(k,b[t]);
                if(cost<nd[i+k]) nd[i+k]=cost;
            }
        }
        dp.swap(nd);
    }
    if(dp[n]>=INF){ printf("0\n"); return 0; }
    lll v=dp[n];
    char buf[64]; int p=0;
    if(v==0){ printf("0\n"); return 0; }
    while(v>0){ buf[p++]=char('0'+(int)(v%10)); v/=10; }
    for(int i=p-1;i>=0;i--) putchar(buf[i]);
    putchar('\n');
    return 0;
}
