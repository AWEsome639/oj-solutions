#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N,W,K; if(scanf("%lld %lld %lld",&N,&W,&K)!=3) return 0;
    printf("%s\n", (long long)K*(N-1)<=W ? "Yes":"No");
    return 0;
}
