#include <bits/stdc++.h>
using namespace std;
static const int LIM=10000000;
static vector<char> isPrime;
static int cnt[10];
static vector<int> seen;
static int stamp, L, ans;
static void dfs(int val, int depth){
    if(depth>0 && isPrime[val] && seen[val]!=stamp){
        seen[val]=stamp; ans++;
    }
    if(depth==L) return;
    for(int d=0; d<=9; d++){
        if(cnt[d]>0){
            cnt[d]--;
            dfs(val*10+d, depth+1);
            cnt[d]++;
        }
    }
}
int main(){
    isPrime.assign(LIM,1);
    isPrime[0]=isPrime[1]=0;
    for(int i=2; 1LL*i*i<LIM; i++){
        if(isPrime[i]){
            for(long long j=1LL*i*i; j<LIM; j+=i) isPrime[(int)j]=0;
        }
    }
    seen.assign(LIM,0);
    int n;
    if(scanf("%d",&n)!=1) return 0;
    stamp=0;
    while(n--){
        char buf[32];
        scanf("%s",buf);
        string s=buf;
        memset(cnt,0,sizeof(cnt));
        for(char ch: s) cnt[ch-'0']++;
        L=s.size();
        stamp++; ans=0;
        dfs(0,0);
        printf("%d\n", ans);
    }
    return 0;
}
