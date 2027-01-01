#include <bits/stdc++.h>
using namespace std;
int main(){
    int K; if(scanf("%d",&K)!=1) return 0;
    vector<long long> A(K);
    for(auto &x:A) scanf("%lld",&x);
    long long L=2,H=2;
    for(int i=K-1;i>=0;--i){
        long long a=A[i];
        L=((L+a-1)/a)*a;
        H=(H/a)*a+a-1;
        if(L>H){ printf("-1\n"); return 0; }
    }
    printf("%lld %lld\n",L,H);
    return 0;
}
