#include <bits/stdc++.h>
using namespace std;
long long solve(int fc, int tc, int c){
    long long from=fc, to=0, step=1;
    if(from==c || to==c) return step;
    for(int guard=0; guard<200000; guard++){
        long long pour=min(from, (long long)tc-to);
        from-=pour; to+=pour; step++;
        if(from==c || to==c) return step;
        if(from==0){ from=fc; step++; }
        if(to==tc){ to=0; step++; }
    }
    return (long long)4e18;
}
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int a,b,c;
        scanf("%d %d %d",&a,&b,&c);
        if(c>max(a,b) || c%__gcd(a,b)!=0){ printf("-1\n"); continue; }
        long long ans=min(solve(a,b,c), solve(b,a,c));
        printf("%lld\n", ans);
    }
    return 0;
}
