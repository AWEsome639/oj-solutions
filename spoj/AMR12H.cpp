#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

static string s;
static int pos_;
static vector<char> typ;   // 'x','M','m'
static vector<int> lc, rc;

static int parse(){
    char c = s[pos_++];
    int id = (int)typ.size();
    typ.push_back(c); lc.push_back(-1); rc.push_back(-1);
    if(c=='M'||c=='m'){
        int a = parse(); int b = parse();
        lc[id]=a; rc[id]=b;
    }
    return id;
}

static int root;
static ld evalF(int u, ld x){
    if(typ[u]=='x') return x;
    ld a = evalF(lc[u], x), b = evalF(rc[u], x);
    if(typ[u]=='M') return a*b;              // P(max<=x)
    return 1.0L - (1.0L-a)*(1.0L-b);          // P(min<=x)
}

int main(){
    // Gauss-Legendre nodes/weights on [-1,1], n points
    const int N = 40;
    vector<ld> X(N), W(N);
    for(int i=0;i<N;i++){
        ld z = cosl(acosl(-1.0L)*(i+0.75L)/(N+0.5L));
        for(int it=0; it<100; it++){
            ld p0=1.0L, p1=z;
            for(int k=2;k<=N;k++){
                ld p2 = ((2.0L*k-1.0L)*z*p1 - (k-1.0L)*p0)/k;
                p0=p1; p1=p2;
            }
            ld dp = N*(z*p1-p0)/(z*z-1.0L);
            ld dz = p1/dp;
            z -= dz;
            if(fabsl(dz) < 1e-19L) break;
        }
        ld p0=1.0L, p1=z;
        for(int k=2;k<=N;k++){ ld p2=((2.0L*k-1.0L)*z*p1-(k-1.0L)*p0)/k; p0=p1; p1=p2; }
        ld dp = N*(z*p1-p0)/(z*z-1.0L);
        X[i]=z; W[i]=2.0L/((1.0L-z*z)*dp*dp);
    }
    int T;
    if(!(cin>>T)) return 0;
    cout.setf(ios::fixed); cout<<setprecision(9);
    while(T--){
        cin>>s;
        typ.clear(); lc.clear(); rc.clear();
        pos_=0;
        root = parse();
        ld integral = 0;   // \int_0^1 F(x) dx
        for(int i=0;i<N;i++){
            ld x = 0.5L*(X[i]+1.0L);
            integral += W[i]*evalF(root, x);
        }
        integral *= 0.5L;
        ld ans = 1.0L - integral;
        if(ans<0 && ans>-1e-12L) ans=0;
        if(ans>1 && ans<1+1e-12L) ans=1;
        cout<<(double)ans<<"\n";
    }
    return 0;
}
