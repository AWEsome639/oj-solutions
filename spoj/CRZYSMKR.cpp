#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    string out;
    out.reserve((size_t)T*4);
    while(T--){
        ll N; scanf("%lld",&N);
        int m=(int)((3*(N%11))%11);
        out += to_string(m);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
