#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n);
    ll S=0;
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; S+=a[i]; }
    ll L,R;
    if(scanf("%lld %lld",&L,&R)!=2)return 0;
    if(S < L*n || S > R*n){ printf("-1\n"); return 0; }
    ll def=0, sur=0;
    for(int i=0;i<n;i++){
        if(a[i]<L) def += L-a[i];
        else if(a[i]>R) sur += a[i]-R;
    }
    printf("%lld\n", def>sur? def : sur);
    return 0;
}
