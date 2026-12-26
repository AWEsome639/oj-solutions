#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int k;
static int n[5];
static unordered_map<ll,ll> memo;
static ll enc(const int a[5]){
    ll x=0;
    for(int i=4;i>=0;i--) x=x*31+a[i];
    return x;
}
static ll dfs(int a[5]){
    ll key=enc(a);
    auto it=memo.find(key);
    if(it!=memo.end()) return it->second;
    bool full=true;
    for(int i=0;i<k;i++) if(a[i]<n[i]) full=false;
    if(full){ memo[key]=1; return 1; }
    ll res=0;
    for(int i=0;i<k;i++){
        if(a[i]<n[i] && (i==0 || a[i]<a[i-1])){
            a[i]++;
            res += dfs(a);
            a[i]--;
        }
    }
    memo[key]=res;
    return res;
}
int main(){
    while(scanf("%d",&k)==1 && k!=0){
        for(int i=0;i<k;i++) scanf("%d",&n[i]);
        for(int i=k;i<5;i++) n[i]=0;
        memo.clear();
        int a[5]={0,0,0,0,0};
        printf("%lld\n", dfs(a));
    }
    return 0;
}
