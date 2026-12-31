#include <bits/stdc++.h>
using namespace std;
int N; long long A[20],B[20];
signed char memo[1<<18];
int memoized[1<<18];
bool win(int mask){
    if(memoized[mask]) return memo[mask];
    memoized[mask]=1; memo[mask]=0;
    for(int i=0;i<N;i++) if(mask>>i&1) for(int j=i+1;j<N;j++) if(mask>>j&1){
        if(A[i]==A[j]||B[i]==B[j]){
            if(!win(mask^(1<<i)^(1<<j))) { memo[mask]=1; return true; }
        }
    }
    return false;
}
int main(){
    scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%lld %lld",&A[i],&B[i]);
    printf("%s\n", win((1<<N)-1)?"Takahashi":"Aoki");
    return 0;
}
