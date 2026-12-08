#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    ll inv=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(a[i]>a[j]) inv++;
    printf("%lld\n", inv);
    return 0;
}
