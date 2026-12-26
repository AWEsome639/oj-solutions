#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static int A[10005], B[10005];
int main(){
    int N; ll K;
    while(scanf("%d %lld",&N,&K)==2){
        for(int i=0;i<N;i++) scanf("%d",&A[i]);
        for(int i=0;i<N;i++) scanf("%d",&B[i]);
        ll costA=A[0], costB=B[0];
        int bestLen=0; ll bestCost=0;
        if(min(costA,costB)<=K){ bestLen=1; bestCost=min(costA,costB); }
        for(int i=1;i<N && bestLen==i;i++){
            ll sum=A[i]+B[i];
            ll newA=min(costA+A[i], costB+sum);
            ll newB=min(costB+B[i], costA+sum);
            costA=newA; costB=newB;
            ll cur=min(costA,costB);
            if(cur<=K){ bestLen=i+1; bestCost=cur; }
            else break;
        }
        printf("%d %lld\n", bestLen, bestCost);
    }
    return 0;
}
