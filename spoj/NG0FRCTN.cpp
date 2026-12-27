#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(){
    ull n;
    string out;
    while(scanf("%llu",&n)==1 && n){
        int L=0;
        while((1ULL<<L) <= n) L++; // smallest L with 2^L > n
        // cumulative through level L = 2^L -1 >= n, level index L
        ull start = 1ULL<<(L-1);
        ull off = n - start;
        ull i=1, j=1;
        for(int k=L-2;k>=0;k--){
            if((off>>k)&1ULL) i += j;
            else j += i;
        }
        out += to_string(i); out += '/'; out += to_string(j); out += '\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
