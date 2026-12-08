#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<long long> x(n),y(n);
    for(int i=0;i<n;i++) scanf("%lld%lld",&x[i],&y[i]);
    long long s=0;
    for(int i=0;i<n;i++){int j=(i+1)%n; s+=x[i]*y[j]-x[j]*y[i];}
    if(s<0)s=-s;
    printf("%lld\n",s/2);
    return 0;
}
