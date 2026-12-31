#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<long long> x(n),y(n),z(n);
    for(int i=0;i<n;i++) scanf("%lld %lld %lld",&x[i],&y[i],&z[i]);
    long long ans=0;
    for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)for(int c=-1;c<=1;c+=2){
        vector<long long> v(n);
        for(int i=0;i<n;i++) v[i]=a*x[i]+b*y[i]+c*z[i];
        sort(v.rbegin(),v.rend());
        long long s=0;
        for(int i=0;i<m;i++) s+=v[i];
        ans=max(ans,s);
    }
    printf("%lld\n",ans);
    return 0;
}
