#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353LL;
int main(){
    int A,B,C,D;
    if(!(cin>>A>>B>>C>>D)) return 0;
    int H=C-A+1, W=D-B+1;
    vector<long long> dp((size_t)H*W, 0);
    auto at=[&](int i,int j)->long long&{ return dp[(size_t)i*W+j]; };
    at(0,0)=1;  // state (i,j) means grid (A+i) x (B+j)
    for(int i=0;i<H;++i){
        for(int j=0;j<W;++j){
            if(i==0&&j==0) continue;
            long long v=0;
            long long rows=A+i, cols=B+j;
            if(i>0){
                v += at(i-1,j)*cols % MOD;
            }
            if(j>0){
                v += at(i,j-1)*rows % MOD;
            }
            if(i>0&&j>0){
                v -= at(i-1,j-1) % MOD * ((rows-1)%MOD) % MOD * ((cols-1)%MOD) % MOD;
            }
            v %= MOD;
            if(v<0) v+=MOD;
            at(i,j)=v;
        }
    }
    cout << at(H-1,W-1)%MOD << "\n";
    return 0;
}
