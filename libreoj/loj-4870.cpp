#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    scanf("%d",&n);
    int cap=n*n;
    vector<int> p(cap+1,0);
    for(int a=1;a<=n;a++)
        for(int b=a;b<=n;b++)
            p[a*a+b*b]++;
    long long ans=0;
    for(int d=1;d<=n;d++)
        for(int h=1;h<d;h++){
            int t=d*d-h*h;
            ans+=p[t];
        }
    printf("%lld\n",ans);
    return 0;
}
// Time: O(n^2), Memory: O(n^2)
