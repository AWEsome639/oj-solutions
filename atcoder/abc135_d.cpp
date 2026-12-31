#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){
    string s; if(!(cin>>s)) return 0;
    vector<long long> dp(13,0); dp[0]=1;
    for(char ch: s){
        vector<long long> nd(13,0);
        int lo=0,hi=9;
        if(ch!='?'){lo=hi=ch-'0';}
        for(int d=lo;d<=hi;d++)
            for(int j=0;j<13;j++)
                if(dp[j]) nd[(j*10+d)%13]=(nd[(j*10+d)%13]+dp[j])%MOD;
        dp.swap(nd);
    }
    printf("%lld\n",dp[5]);
    return 0;
}
