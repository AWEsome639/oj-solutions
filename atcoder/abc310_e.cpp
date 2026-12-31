#include <bits/stdc++.h>
using namespace std;
char S[1000005];
int main(){
    int N; scanf("%d",&N); scanf("%s",S);
    long long dp0=0,dp1=0,ans=0;
    for(int j=0;j<N;j++){
        long long n0,n1;
        if(S[j]=='0'){ n1=dp0+dp1; n0=1; }
        else { n1=dp0+1; n0=dp1; }
        dp0=n0; dp1=n1; ans+=dp1;
    }
    printf("%lld\n",ans);
    return 0;
}
