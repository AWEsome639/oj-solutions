#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,k;
    scanf("%d %d",&n,&k);
    vector<long long> p2(n+2,0), p1(n+2,0), cur(n+2,0);
    long long ans = LLONG_MAX;
    for(int i=1;i<=n;i++){
        fill(cur.begin(),cur.end(),0);
        for(int j=1;j<=i;j++){
            int a;
            scanf("%d",&a);
            long long s = p1[j-1] + p1[j] - p2[j-1] + 1;
            if(s<=k) ans=min(ans,(long long)a);
            cur[j]=s;
        }
        p2=p1; p1=cur;
    }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n^2), Memory: O(n)
