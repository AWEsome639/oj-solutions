#include <bits/stdc++.h>
using namespace std;
int main(){
    char buf[200005];
    if(scanf("%s",buf)!=1) return 1;
    int n=strlen(buf);
    vector<long long> cnt(2019,0);
    cnt[0]=1;
    long long p10=1, r=0, ans=0;
    for(int i=n-1;i>=0;i--){
        r = (r + (long long)(buf[i]-'0')*p10) % 2019;
        p10 = p10*10 % 2019;
        ans += cnt[r];
        cnt[r]++;
    }
    printf("%lld\n",ans);
    return 0;
}
