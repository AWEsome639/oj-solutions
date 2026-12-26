#include <bits/stdc++.h>
using namespace std;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    char s[64];
    while(t--){
        scanf("%s",s);
        int len=(int)strlen(s), runs=1;
        for(int i=1;i<len;i++) if(s[i]!=s[i-1]) runs++;
        printf("%lld\n", 1LL << (len-runs));
    }
    return 0;
}
