#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int dig(ll x){ int c=0; while(x){ c++; x/=10; } return c; }
int main(){
    const ll LIM=(ll)1<<31;
    vector<ll> L(1,0), T(1,0);   // L[n]=len(S_n), T[n]=sum_{j<=n} L[j]
    for(ll n=1;;n++){
        ll ln=L[n-1]+dig(n);
        ll tn=T[n-1]+ln;
        L.push_back(ln); T.push_back(tn);
        if(tn>LIM+10) break;
    }
    int t; if(scanf("%d",&t)!=1)return 0;
    while(t--){
        ll i; if(scanf("%lld",&i)!=1) return 0;
        // 找最小的 n 使 T[n] >= i
        int lo=1, hi=(int)T.size()-1, n=-1;
        while(lo<=hi){ int mid=(lo+hi)/2; if(T[mid]>=i){ n=mid; hi=mid-1; } else lo=mid+1; }
        ll r = i - T[n-1];   // S_n 内的位置
        // 找最小的 m 使 L[m] >= r
        lo=1; hi=(int)L.size()-1; int m=-1;
        while(lo<=hi){ int mid=(lo+hi)/2; if(L[mid]>=r){ m=mid; hi=mid-1; } else lo=mid+1; }
        ll p = r - L[m-1];   // 数字 m 内的第 p 位
        char buf[24]; int len=0;
        ll v=m;
        char tmp[24]; int k=0;
        while(v){ tmp[k++]=char('0'+v%10); v/=10; }
        for(int q=k-1;q>=0;q--) buf[len++]=tmp[q];
        printf("%c\n", buf[p-1]);
    }
    return 0;
}
