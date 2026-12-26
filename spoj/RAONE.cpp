#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static string digs;
static int L;
static ll memo[12][200][2];
static bool seen[12][200][2];
static ll dfs(int pos, int diff, bool tight){
    if(pos==L) return diff==0 ? 1 : 0;
    int idx=diff+90;
    if(!tight && seen[pos][idx][0]) return memo[pos][idx][0];
    int lim=tight ? (digs[pos]-'0') : 9;
    ll res=0;
    for(int d=0; d<=lim; d++){
        int posFromRight = L - pos; // 1-based
        int ndiff = diff + ((posFromRight%2==0) ? d : -d);
        if(ndiff < -90 || ndiff > 90) continue;
        res += dfs(pos+1, ndiff, tight && (d==lim));
    }
    if(!tight){ seen[pos][idx][0]=true; memo[pos][idx][0]=res; }
    return res;
}
static ll countUpTo(ll X){
    if(X<0) return 0;
    digs=to_string(X); L=digs.size();
    memset(seen,0,sizeof(seen));
    // want final diff == 1 (even - odd == 1); adjust dfs target check via offset: easiest transform: dfs returns count diff==0, so shift initial diff = -1? Instead compute diff relative target:
    return dfs(0, -1, true);
}
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        ll from,to; scanf("%lld %lld",&from,&to);
        printf("%lld\n", countUpTo(to)-countUpTo(from-1));
    }
    return 0;
}
