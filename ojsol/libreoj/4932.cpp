#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    while(n--){
        long long L1,R1,L2,R2;
        cin >> L1 >> R1 >> L2 >> R2;
        long long ans=0, l=1, hi=min(R1,R2);
        while(l<=hi){
            long long q1=R1/l, q2=R2/l;
            long long r1 = q1? R1/q1 : (long long)4e18;
            long long r2 = q2? R2/q2 : (long long)4e18;
            long long R=min(r1,r2);
            if(R*q1 > L1-1 && R*q2 > L2-1) ans=max(ans,R);
            l=R+1;
        }
        cout << ans << '\n';
    }
    return 0;
}