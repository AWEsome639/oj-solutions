#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    int cost[10]={0,2,5,5,4,5,6,3,7,6};
    vector<int> A(M);
    for(int i=0;i<M;i++) scanf("%d",&A[i]);
    const int NEG=-1000000000;
    vector<int> dp(N+1,NEG);
    dp[0]=0;
    for(int i=1;i<=N;i++){
        for(int k=0;k<M;k++){
            int c=cost[A[k]];
            if(i-c>=0 && dp[i-c]!=NEG){
                int v=dp[i-c]+1;
                if(v>dp[i]) dp[i]=v;
            }
        }
    }
    sort(A.begin(),A.end(),greater<int>());
    string res;
    int rem=N;
    while(rem>0){
        for(int k=0;k<M;k++){
            int c=cost[A[k]];
            if(rem-c>=0 && dp[rem-c]==dp[rem]-1){
                res.push_back((char)('0'+A[k]));
                rem-=c;
                break;
            }
        }
    }
    printf("%s\n",res.c_str());
    return 0;
}
