#include <bits/stdc++.h>
using namespace std;
const long long P = 10000019;

long long norm(long long x){ x%=P; if(x<0)x+=P; return x; }
long long pw(long long a,long long e){ long long r=1;a=norm(a); while(e){ if(e&1)r=r*a%P; a=a*a%P; e>>=1;} return r; }

struct Op { int type; long long a,b; };

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n; cin >> n;
    int q; cin >> q;
    vector<Op> ops(q);
    for (int k=0;k<q;k++){
        int t; cin >> t;
        ops[k].type=t;
        if(t==1||t==5){ cin >> ops[k].a; if(t==1) cin >> ops[k].b; }
        else if(t==2||t==3||t==4){ cin >> ops[k].a; }
    }
    int t; cin >> t;
    vector<pair<long long,long long>> pr(t);
    for (int i=0;i<t;i++) cin >> pr[i].first >> pr[i].second;

    long long M=1, A=0, S=0;
    unordered_map<long long,long long> base;
    base.reserve(1<<16);
    long long nmod = norm(n);
    long long ans=0;

    auto apply = [&](const Op &o){
        if(o.type==1){
            long long i=o.a, val=norm(o.b);
            long long old = (base.count(i)) ? norm(M*base[i]+A) : A;
            S = norm(S + val - old);
            long long invM = pw(M, P-2);
            base[i] = norm((val-A)*invM);
        } else if(o.type==2){
            long long v=norm(o.a);
            A=norm(A+v); S=norm(S+nmod*v);
        } else if(o.type==3){
            long long v=norm(o.a);
            M=M*v%P; A=A*v%P; S=S*v%P;
        } else if(o.type==4){
            long long v=norm(o.a);
            M=1; A=v; S=nmod*v%P;
            base.clear();
        } else if(o.type==5){
            long long i=o.a;
            long long cur = base.count(i) ? norm(M*base[i]+A) : A;
            ans=norm(ans+cur);
        } else if(o.type==6){
            ans=norm(ans+S);
        }
    };

    for (auto &prs : pr){
        long long a=prs.first%q, b=prs.second%q;
        long long cur=a;
        for (int j=1;j<=q;j++){
            cur=(cur+b)%q;
            apply(ops[cur]);
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(t q + q log P), Memory: O(q)
