#include <bits/stdc++.h>
using namespace std;
static bool can(int d, int b, int M){
    long long sum=0, c=1;
    int lim=min(d,b);
    for(int i=1;i<=lim;i++){
        c = c * (d - i + 1) / i;
        sum += c;
        if(sum >= M) return true;
    }
    return false;
}
int main(){
    int P;
    if(scanf("%d",&P)!=1) return 0;
    while(P--){
        int id,B,M;
        scanf("%d %d %d",&id,&B,&M);
        int lo=0, hi=M;
        while(lo<hi){
            int mid=(lo+hi)/2;
            if(can(mid,B,M)) hi=mid; else lo=mid+1;
        }
        printf("%d %d\n", id, lo);
    }
    return 0;
}
