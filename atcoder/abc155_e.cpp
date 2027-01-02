#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;
    if(!(cin>>s)) return 0;
    const long long INF = (long long)4e18;
    long long dp0 = 0, dp1 = INF; // dp1: borrow from higher digit
    for(int i=(int)s.size()-1;i>=0;--i){
        int d = s[i]-'0';
        long long n0 = INF, n1 = INF;
        for(int b=0;b<2;++b){
            long long cur = (b? dp1 : dp0);
            if(cur>=INF) continue;
            long long e = d + b;
            if(e <= 9){
                n0 = min(n0, cur + e);
                n1 = min(n1, cur + (10 - e));
            } else { // e == 10: pay zero notes here, keep borrow
                n1 = min(n1, cur);
            }
        }
        dp0 = n0; dp1 = n1;
    }
    cout << min(dp0, dp1 + 1) << "\n";
    return 0;
}
