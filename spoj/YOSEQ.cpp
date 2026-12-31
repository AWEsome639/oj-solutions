#include <bits/stdc++.h>
using namespace std;
int main(){
    static char s[100005];
    if(scanf("%100000s",s)!=1) return 0;
    int n=(int)strlen(s);
    for(int L=1;L<=7;L++){
        long long base = (L==1) ? 0 : (long long)pow(10.0,L-1);
        long long top  = (long long)pow(10.0,L) - 1;
        unordered_set<long long> seen;
        seen.reserve((size_t)n*2+16);
        for(int i=0;i+L<=n;i++){
            if(L>=2 && s[i]=='0') continue; /* decimal representation has no leading zeros */
            long long v=0;
            for(int k=0;k<L;k++) v=v*10+(s[i+k]-'0');
            seen.insert(v);
        }
        for(long long v=base;v<=top;v++){
            if(!seen.count(v)){ printf("%lld\n",v); return 0; }
        }
    }
    printf("10000000\n");
    return 0;
}
