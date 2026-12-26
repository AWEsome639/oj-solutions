#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll dp[225][12][225];
static const ll CAP = 4000000000000000000LL;
static bool vis[225][12][225];
static ll solve(int minv, int parts, int total){
    if(parts==0) return total==0 ? 1 : 0;
    if(total < 0) return 0;
    if((ll)minv * parts > total) return 0;
    if(minv > total) return 0;
    if(parts==1) return total>=minv ? 1 : 0;
    if(minv>=224) return 0;
    if(vis[minv][parts][total]) return dp[minv][parts][total];
    vis[minv][parts][total]=true;
    __int128 a = solve(minv+1, parts, total);
    __int128 b = solve(minv, parts-1, total-minv);
    __int128 r = a + b;
    ll res = r > CAP ? CAP : (ll)r;
    dp[minv][parts][total]=res;
    return res;
}
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int m,n; ll k;
        scanf("%d %d %lld",&m,&n,&k);
        memset(vis,0,sizeof(vis));
        int prev=1, rem=m, parts=n;
        vector<int> ans;
        for(int pos=0; pos<n; pos++){
            for(int x=prev; x<=rem; x++){
                ll ways;
                if(parts-1==0) ways = (rem-x==0 ? 1 : 0);
                else if((ll)x*(parts-1) > rem-x) ways=0;
                else ways = solve(x, parts-1, rem-x);
                if(k > ways) k -= ways;
                else {
                    ans.push_back(x);
                    prev=x; rem-=x; parts--;
                    break;
                }
            }
        }
        for(int i=0;i<n;i++){ if(i) putchar(' '); printf("%d", ans[i]); }
        printf("\n");
    }
    return 0;
}
