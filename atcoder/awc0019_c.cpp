#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> A(N);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    sort(A.begin(),A.end());
    long long g=1;
    for(int i=0;i+1<N;i++) if(A[i+1]!=A[i]+1) g++;
    printf("%lld\n",g);
    return 0;
}
