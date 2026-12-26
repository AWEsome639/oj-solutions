#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int b;
    if(scanf("%d",&b)!=1) return 0;
    for(int r=1;r<=b;r++){
        int s; scanf("%d",&s);
        int m=s-1;
        ll bestSum=LLONG_MIN; int bestI=1,bestJ=2;
        ll cur=0; int cs=1;
        for(int k=1;k<=m;k++){
            ll x; scanf("%lld",&x);
            if(cur<0){ cur=x; cs=k; }
            else cur+=x;
            int i=cs, j=k+1;
            if(cur>bestSum ||
               (cur==bestSum && (j-i)>(bestJ-bestI)) ||
               (cur==bestSum && (j-i)==(bestJ-bestI) && i<bestI)){
                bestSum=cur; bestI=i; bestJ=j;
            }
        }
        if(bestSum>0) printf("The nicest part of route %d is between stops %d and %d\n", r, bestI, bestJ);
        else printf("Route %d has no nice parts\n", r);
    }
    return 0;
}
