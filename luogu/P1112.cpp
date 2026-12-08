#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    int l,r; ll L,R; int k;
    if(scanf("%d %d %lld %lld %d",&l,&r,&L,&R,&k)!=5) return 0;
    int sz=(int)(R-L+1);
    vector<unsigned char> cnt(sz,0);
    for(int b=l;b<=r;b++){
        // 单位数：x < b
        for(ll x=L;x<=R && x<b;x++) cnt[(int)(x-L)]++;
        // 多位数：交替 a,c
        for(int d=2;d<=24;d++){
            // 检查 b^(d-1) > R 则更长的不必考虑
            ll p=1; bool big=false;
            for(int t=1;t<d;t++){ p*=b; if(p>R){ big=true; break; } }
            if(big) break;
            for(int a=1;a<b;a++)for(int c=0;c<b;c++){
                if(c==a) continue;
                ll v=0;
                for(int t=0;t<d;t++) v = v*b + ((t%2==0)? a : c);
                if(v>=L && v<=R) cnt[(int)(v-L)]++;
            }
        }
    }
    for(int i=0;i<sz;i++) if(cnt[i]==k) printf("%lld\n", L+i);
    return 0;
}
