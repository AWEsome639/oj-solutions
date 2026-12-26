#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static void print128(i128 x){
    if(x==0){putchar('0');putchar('\n');return;}
    char s[50]; int n=0;
    while(x>0){s[n++]='0'+(int)(x%10);x/=10;}
    while(n--) putchar(s[n]);
    putchar('\n');
}
int main(){
    int M,N;
    while(scanf("%d%d",&M,&N)==2 && (M||N)){
        vector<i128> dp(N+1,0),ndp(N+1,0);
        dp[0]=1;
        for(int i=0;i<M;i++){
            int A,B;scanf("%d%d",&A,&B);
            if(A<0)A=0;
            fill(ndp.begin(),ndp.end(),0);
            for(int j=0;j<=N;j++) if(dp[j]){
                for(int x=A;x<=B && j+x<=N;x++) ndp[j+x]+=dp[j];
            }
            dp.swap(ndp);
        }
        print128(dp[N]);
    }
    return 0;
}
