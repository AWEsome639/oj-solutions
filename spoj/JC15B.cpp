#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; string S;
    if(!(cin>>N>>S)) return 0;
    long long x=1,y=0;
    for(int i=N-1;i>=0;i--){
        if(i>=(int)S.size()) continue;
        long long nx,ny;
        if(S[i]=='U'){ nx=x-y; ny=x+y; }
        else { nx=x+y; ny=y-x; }
        x=nx; y=ny;
    }
    printf("%lld %lld\n", x, y);
    return 0;
}
