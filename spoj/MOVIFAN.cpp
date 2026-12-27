#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    const ll MOD=1000000007LL;
    while(t--){
        int n; long long l;
        scanf("%d %lld",&n,&l);
        vector<long long> s(n);
        for(int i=0;i<n;i++) scanf("%lld",&s[i]);
        sort(s.begin(), s.end());
        vector<ll> endc(n);
        ll acc=0, total=0;
        int ptr=0;
        for(int i=0;i<n;i++){
            while(ptr<i && s[ptr] + l <= s[i]){
                acc += endc[ptr];
                if(acc>=MOD) acc-=MOD;
                ptr++;
            }
            endc[i] = acc + 1;
            if(endc[i]>=MOD) endc[i]-=MOD;
            total += endc[i];
            if(total>=MOD) total-=MOD;
        }
        printf("%lld\n", total);
    }
    return 0;
}
