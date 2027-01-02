#include <bits/stdc++.h>
using namespace std;
int main(){
    long long A[7],B[7];
    for(int i=0;i<7;i++) scanf("%lld",&A[i]);
    for(int i=0;i<7;i++) scanf("%lld",&B[i]);
    long long s=0; for(int i=0;i<7;i++) s+=A[i]*B[i];
    printf("%lld\n",s);
    return 0;
}
