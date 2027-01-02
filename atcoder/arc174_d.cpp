#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
static ll p10[19];
static int digits(ll v){ int d=0; while(v){ d++; v/=10; } return d?d:1; }
int main(){
    p10[0]=1; for(int i=1;i<19;i++) p10[i]=p10[i-1]*10;
    int T; if(scanf("%d",&T)!=1) return 1;
    string out;
    while(T--){
        ll N; scanf("%lld",&N);
        lll cnt=0;
        for(int d=1; d<=19; d++){
            lll lo_d = (d==1)? (lll)1 : (lll)p10[d-2]*10;
            lll hi_d = (lll)p10[d-1]*10 - 1;
            for(int m=0; m<d; m++){
                if(m>18) break;
                ll base=p10[m];
                for(int dl=-3; dl<=2; dl++){
                    lll yy = (lll)base + dl;
                    if(yy<1) continue;
                    ll y=(ll)yy;
                    if(digits(y)+m != d) continue;
                    lll low1=(lll)y*base, high1=(lll)y*base + base - 1;
                    lll low2=(lll)y*y, high2=(lll)(y+1)*(y+1) - 1;
                    lll lo = low1>low2?low1:low2;
                    lll hi = high1<high2?high1:high2;
                    if(lo<lo_d) lo=lo_d;
                    if(hi>hi_d) hi=hi_d;
                    if(hi>(lll)N) hi=(lll)N;
                    if(hi>=lo) cnt += hi-lo+1;
                }
            }
        }
        out += to_string((ll)cnt); out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
