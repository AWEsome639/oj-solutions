#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,A;
    if(!(cin>>N>>A)) return 0;
    vector<int> x(N);
    int maxSum=0;
    for(int i=0;i<N;++i){ cin>>x[i]; maxSum+=x[i]; }
    const int S=2505;
    static long long dp[55][S];
    dp[0][0]=1;
    for(int i=0;i<N;++i){
        int v=x[i];
        for(int k=i;k>=0;--k){
            for(int s=S-1-v;s>=0;--s){
                if(dp[k][s]) dp[k+1][s+v] += dp[k][s];
            }
        }
    }
    long long ans=0;
    for(int k=1;k<=N;++k){
        long long t=(long long)A*k;
        if(t<S) ans += dp[k][t];
    }
    cout << ans << "\n";
    return 0;
}
