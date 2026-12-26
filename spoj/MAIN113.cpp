#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<ll> ans(31,0);
    ans[1]=3; ans[2]=9;
    ll dp[3][3];
    for(int a=0;a<3;a++) for(int b=0;b<3;b++) dp[a][b]=1;
    for(int len=3;len<=30;len++){
        ll ndp[3][3]={{0}};
        for(int a=0;a<3;a++) for(int b=0;b<3;b++) for(int c=0;c<3;c++){
            bool allDiff = (a!=b && b!=c && a!=c);
            if(!allDiff) ndp[b][c]+=dp[a][b];
        }
        ll s=0;
        for(int a=0;a<3;a++) for(int b=0;b<3;b++){ dp[a][b]=ndp[a][b]; s+=dp[a][b]; }
        ans[len]=s;
    }
    while(T--){ int n; scanf("%d",&n); printf("%lld\n", ans[n]); }
    return 0;
}
