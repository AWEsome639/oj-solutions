#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N,A,B,C,D;
    if(!(cin>>N>>A>>B>>C>>D)) return 0;
    long long t = B - A;
    bool ok=false;
    for(long long x=0;x<=N-1;++x){
        long long down = (N-1-x);
        long long lo = x*C - down*D;
        long long hi = x*D - down*C;
        if(lo<=t && t<=hi){ ok=true; break; }
    }
    cout << (ok? "YES\n":"NO\n");
    return 0;
}
