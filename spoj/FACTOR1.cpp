#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
using namespace std;
typedef long long ll;
typedef vector<ll> Poly; // coeff[0] = constant
static Poly mulPoly(const Poly &a, const Poly &b){
    Poly r(a.size()+b.size()-1, 0);
    for(size_t i=0;i<a.size();i++) for(size_t j=0;j<b.size();j++) r[i+j]+=a[i]*b[j];
    return r;
}
static Poly divPoly(const Poly &a, const Poly &b){ // exact division, both monic
    Poly r=a;
    Poly q(a.size());
    int db=(int)b.size()-1;
    for(int i=(int)a.size()-1;i>=db;i--){
        ll c = r[i]/b[db];
        q[i-db]=c;
        for(int j=0;j<=db;j++) r[i-db+j]-=c*b[j];
    }
    while(q.size()>1 && q.back()==0) q.pop_back();
    return q;
}
static std::map<int,Poly> memo;
static Poly cyclotomic(int n){
    if(memo.count(n)) return memo[n];
    Poly num(n+1,0); num[0]=-1; num[n]=1;
    for(int d=1;d<n;d++) if(n%d==0){ Poly p=cyclotomic(d); num=divPoly(num,p); }
    memo[n]=num;
    return num;
}
static bool cmpPoly(const Poly &A, const Poly &B){
    if(A.size()!=B.size()) return A.size()<B.size();
    for(int i=(int)A.size()-1;i>=0;i--){
        if(A[i]!=B[i]){
            ll aa=A[i]<0?-A[i]:A[i], bb=B[i]<0?-B[i]:B[i];
            if(aa!=bb) return aa<bb;
            return A[i]<B[i];
        }
    }
    return false;
}
static string polyStr(const Poly &p){
    string s;
    int deg=(int)p.size()-1;
    for(int i=deg;i>=0;i--){
        ll c=p[i];
        if(c==0) continue;
        bool first = s.empty();
        if(i==0){
            if(first){ s += (c>0? "": "-"); s += to_string(c<0?-c:c); }
            else { s += (c>0? "+": "-"); s += to_string(c<0?-c:c); }
            continue;
        }
        string term;
        if(c==1){ term=""; }
        else if(c==-1){ term="-"; }
        else { term = (c<0? "-": "") + to_string(c<0?-c:c); }
        if(!first){
            if(c>0) s += "+";
        }
        s += term;
        s += "x";
        if(i>1){ s += "^"; s += to_string(i); }
        if(i==1 || (s.size() && false)) {}
    }
    if(s.empty()) s="0";
    return s;
}
int main(){
    int n;
    while(scanf("%d",&n)==1){
        if(n==0) break;
        vector<Poly> phis;
        for(int d=1;d<=n;d++) if(n%d==0) phis.push_back(cyclotomic(d));
        sort(phis.begin(), phis.end(), cmpPoly);
        string out;
        for(size_t i=0;i<phis.size();i++){ out += "("; out += polyStr(phis[i]); out += ")"; }
        printf("%s\n", out.c_str());
    }
    return 0;
}
