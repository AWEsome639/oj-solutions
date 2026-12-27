#include <bits/stdc++.h>
using namespace std;
static long long bit[1000005];
int main(){
    int N, Q;
    if(scanf("%d %d",&N,&Q)!=2) return 0;
    for(int i=0;i<Q;i++){
        char op[10];
        scanf("%s", op);
        if(op[0]=='a'){
            int P, F; scanf("%d %d",&P,&F);
            for(int x=P; x<=N; x+=x&-x) bit[x]+=F;
        } else {
            int A, B; scanf("%d %d",&A,&B);
            long long res=0;
            for(int x=B; x>0; x-=x&-x) res+=bit[x];
            for(int x=A-1; x>0; x-=x&-x) res-=bit[x];
            printf("%lld\n", res);
        }
    }
    return 0;
}
