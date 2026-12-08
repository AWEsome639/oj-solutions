#include <cstdio>
#include <string>
using namespace std;
typedef long long ll;
const ll P=1000000007;
ll modStr(const string&s,ll k){ ll r=0; for(char c:s) r=(r*10+(c-'0'))%k; return r; }
ll pw(ll a,ll e){ a%=P; ll r=1; while(e){ if(e&1) r=r*a%P; a=a*a%P; e>>=1; } return r; }
int main(){
    char bufn[2000005], bufm[2000005];
    ll a,b,c,d;
    if(scanf("%s %s %lld %lld %lld %lld",bufn,bufm,&a,&b,&c,&d)!=6) return 0;
    string n=bufn, m=bufm;
    ll Pm1=P-1;
    ll m1_pm1=(modStr(m,Pm1)-1+Pm1)%Pm1;   // (m-1) mod (P-1)
    ll m1_p  =(modStr(m,P  )-1+P  )%P;     // (m-1) mod P
    bool mIs1 = (m=="1");
    ll n1_pm1=(modStr(n,Pm1)-1+Pm1)%Pm1;
    ll n1_p  =(modStr(n,P  )-1+P  )%P;
    bool nIs1 = (n=="1");
    // A = a^(m-1), B = b*(1+a+...+a^{m-2})
    ll A, B;
    ll am=a%P;
    if(am==0) A = m1_pm1==0 ? 1%P : 0;
    else A = pw(am, m1_pm1);
    if(am==1) B = (b%P)*m1_p%P;
    else {
        ll num=(A-1+P)%P;
        B = (b%P)*num%P*pw((am-1+P)%P, P-2)%P;
    }
    ll F1m = (A + B) % P;    // F[1][1]=1
    if(nIs1){ printf("%lld\n", F1m); return 0; }
    // 行间：X = A*c, Y = A*d + B
    ll X = A*(c%P)%P;
    ll Y = (A*(d%P)%P + B)%P;
    ll ans;
    if(X==1){
        ans = (F1m + Y*n1_p%P)%P;
    } else {
        ll Xk = pw(X, n1_pm1);
        ll geom = (Xk-1+P)%P * pw((X-1+P)%P, P-2)%P;
        ans = (Xk*F1m%P + Y*geom%P)%P;
    }
    printf("%lld\n", ans);
    return 0;
}
