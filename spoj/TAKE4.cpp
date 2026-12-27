#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        long long n,m; scanf("%lld %lld",&n,&m);
        if(n%(m+1)!=0) printf("player1 wins\n");
        else printf("player2 wins\n");
    }
    return 0;
}
