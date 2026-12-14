#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n; cin>>n;
    long long ans=0;
    for(long long d=1;d*d<=n;d++){
        if(n%d!=0) continue;
        long long ds[2]={d,n/d};
        for(int e=0;e<2;e++){
            long long D=ds[e];
            long long t=D-1;
            for(long long p=2;p<=t/p;p++){
                if(t%p==0){
                    if(p>=2 && t/p>=3) ans++;
                    long long q=t/p;
                    if(q!=p && q>=2 && t/q>=3) ans++;
                }
            }
        }
    }
    cout<<ans<<"\n";
    return 0;
}
// Time: O(sqrt n), Memory: O(1)
