#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<ll> A(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    sort(A.begin(), A.end(), greater<ll>());
    ll s = 0;
    for(int i=0;i<N;i+=2) s += A[i];
    printf("%lld\n", s);
    return 0;
}
