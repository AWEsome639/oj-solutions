#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
int main(){
    int N,x;
    scanf("%d%d",&N,&x);
    int H=N-x;
    vector<long long> inv(N+2);
    inv[1]=1;
    for(int i=2;i<=N+1;i++) inv[i]=MOD-(MOD/i)*inv[MOD%i]%MOD;
    vector<long long> sumAcol(H+1,0);
    long long target=0;
    for(int j=0;j<=x;j++){
        long long rowSumB=0;
        for(int k=0;k<=H;k++){
            long long A;
            if(j+k==0) A=0;
            else{
                A=(sumAcol[k]+rowSumB)%MOD*inv[j+k]%MOD;
            }
            long long B=A;
            if(j+k>0) B=(B+(long long)j*inv[j+k])%MOD;
            if(j==x && k==H) target=A;
            sumAcol[k]=(sumAcol[k]+A)%MOD;
            rowSumB=(rowSumB+B)%MOD;
        }
    }
    long long fact=1;
    for(int i=2;i<=N;i++) fact=fact*i%MOD;
    printf("%lld\n",target*fact%MOD);
    return 0;
}
// Time: O(N^2), Memory: O(N)
