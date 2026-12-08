#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef complex<double> cd;
static const double PI = 3.14159265358979323846;
void fft(vector<cd>& a, bool inv){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2; len<=n; len<<=1){
        double ang = 2*PI/len*(inv?-1:1);
        cd wl(cos(ang), sin(ang));
        for(int i=0;i<n;i+=len){
            cd w(1);
            for(int j=0;j<len/2;j++){
                cd u=a[i+j], v=a[i+j+len/2]*w;
                a[i+j]=u+v; a[i+j+len/2]=u-v; w*=wl;
            }
        }
    }
    if(inv) for(auto &x: a) x/=n;
}
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    vector<int> x(n), y(n);
    ll A=0, Sx=0, Sy=0;
    for(int i=0;i<n;i++){ scanf("%d",&x[i]); A += (ll)x[i]*x[i]; Sx += x[i]; }
    for(int i=0;i<n;i++){ scanf("%d",&y[i]); A += (ll)y[i]*y[i]; Sy += y[i]; }
    int sz=1; while(sz < 3*n) sz<<=1;
    vector<cd> a(sz), b(sz);
    for(int i=0;i<n;i++) a[i] = x[n-1-i];
    for(int i=0;i<2*n;i++) b[i] = y[i%n];
    fft(a,false); fft(b,false);
    for(int i=0;i<sz;i++) a[i]*=b[i];
    fft(a,true);
    ll bestcorr = LLONG_MIN;
    for(int s=0;s<n;s++){
        ll v = (ll)llround(a[n-1+s].real());
        bestcorr = max(bestcorr, v);
    }
    ll D = Sx - Sy;
    ll bestc = LLONG_MAX;
    // vertex at -D/n
    ll c0 = (ll)floor((-1.0*D)/n) - 2;
    for(ll c=c0; c<=c0+6; c++){
        ll val = (ll)n*c*c + 2*c*D;
        bestc = min(bestc, val);
    }
    ll ans = A - 2*bestcorr + bestc;
    printf("%lld\n", ans);
    return 0;
}
