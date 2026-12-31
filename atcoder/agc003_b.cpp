#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 1;
    vector<long long> A(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    long long ans=0;
    for(int i=0;i<N;i++){
        if(i+1<N && (A[i]%2==1) && A[i+1]>0){ A[i]--; A[i+1]--; ans++; }
        ans += A[i]/2;
    }
    printf("%lld\n",ans);
    return 0;
}
