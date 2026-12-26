#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N, tc=0;
    while(scanf("%d",&N)==1 && N!=0){
        tc++;
        ll ans=1;
        if(N>=3){
            for(int i=0;i<N-2;i++) ans*=N;
        }
        printf("Case %d, N = %d, # of different labelings = %lld\n", tc, N, ans);
    }
    return 0;
}
