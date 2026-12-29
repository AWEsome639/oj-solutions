#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
struct Prim { int type; ld c,r,m,b; };
struct Seg { Prim p; ld l,r; };
static const ld PI = acosl(-1.0L);
static ld yval(const Prim &p, ld x){
    if(p.type==1) return p.m*x+p.b;
    ld t=x-p.c; ld v=p.r*p.r-t*t; if(v<0) v=0;
    return sqrtl(v);
}
static vector<Seg> makePieces(ld c1,ld r1,ld c2,ld r2){
    vector<Seg> out;
    if(r1<=0 && r2<=0) return out;
    ld d=c2-c1;
    if(r1>=r2 && r1-r2 >= d-1e-18L){
        out.push_back({Prim{0,c1,r1,0,0}, c1-r1, c1+r1});
        return out;
    }
    if(r2>=r1 && r2-r1 >= d-1e-18L){
        out.push_back({Prim{0,c2,r2,0,0}, c2-r2, c2+r2});
        return out;
    }
    if(fabsl(r1-r2) < 1e-18L){
        if(r1>0) out.push_back({Prim{0,c1,r1,0,0}, c1-r1, c1});
        out.push_back({Prim{1,0,0,0,r1}, c1, c2});
        if(r2>0) out.push_back({Prim{0,c2,r2,0,0}, c2, c2+r2});
        return out;
    }
    ld sin=(r2-r1)/d;
    if(sin>1) sin=1; if(sin<-1) sin=-1;
    ld cos=sqrtl(max((ld)1e-30L, 1.0L-sin*sin));
    ld xt1=c1 - r1*sin, xt2=c2 - r2*sin;
    ld yt1=r1*cos, yt2=r2*cos;
    if(r1>0 && xt1 > c1-r1 + 1e-18L){
        out.push_back({Prim{0,c1,r1,0,0}, c1-r1, xt1});
    }
    // tangent line through points (xt1,yt1),(xt2,yt2)
    ld m=(yt2-yt1)/(xt2-xt1);
    ld b=yt1 - m*xt1;
    out.push_back({Prim{1,0,0,m,b}, xt1, xt2});
    if(r2>0 && c2+r2 > xt2 + 1e-18L){
        out.push_back({Prim{0,c2,r2,0,0}, xt2, c2+r2});
    }
    return out;
}
static vector<ld> rootsBetween(const Prim &g, const Prim &h, ld L, ld R){
    vector<ld> rs;
    if(g.type==1 && h.type==1){
        ld dm=g.m-h.m, db=g.b-h.b;
        if(fabsl(dm)>1e-24L){
            ld x=-db/dm;
            if(x>L+1e-15L && x<R-1e-15L) rs.push_back(x);
        }
    } else if(g.type==0 && h.type==0){
        ld dc=g.c-h.c;
        if(fabsl(dc)>1e-24L){
            ld num=(g.c*g.c-g.r*g.r) - (h.c*h.c-h.r*h.r);
            ld x=num/(2.0L*dc); // (c1^2-r1^2 - (c2^2-r2^2))/(2*(c1-c2))
            if(x>L+1e-15L && x<R-1e-15L) rs.push_back(x);
        }
    } else {
        const Prim &arc = (g.type==0?g:h);
        const Prim &line = (g.type==1?g:h);
        ld m=line.m, b=line.b, c=arc.c, r=arc.r;
        ld A=1+m*m;
        ld B=2*(m*b-c);
        ld C=b*b+c*c-r*r;
        ld disc=B*B-4*A*C;
        if(disc>=-1e-18L*max((ld)1.0L,B*B)){
            if(disc<0) disc=0;
            disc=sqrtl(disc);
            ld x1=(-B-disc)/(2*A), x2=(-B+disc)/(2*A);
            for(ld x: {x1,x2}){
                if(x>L+1e-15L && x<R-1e-15L){
                    ld yl=m*x+b;
                    if(yl>=-1e-12L) rs.push_back(x);
                }
            }
        }
    }
    sort(rs.begin(), rs.end());
    return rs;
}
static bool samePrim(const Prim &a, const Prim &b){
    if(a.type!=b.type) return false;
    if(a.type==1) return fabsl(a.m-b.m)<1e-11L && fabsl(a.b-b.b)<1e-9L;
    return fabsl(a.c-b.c)<1e-11L && fabsl(a.r-b.r)<1e-11L;
}
static void appendSeg(vector<Seg> &out, const Prim &p, ld l, ld r){
    if(r-l<=1e-15L) return;
    if(!out.empty() && samePrim(out.back().p,p) && fabsl(out.back().r-l)<1e-10L){
        out.back().r=r;
        return;
    }
    out.push_back({p,l,r});
}
static vector<Seg> mergeEnv(const vector<Seg> &E, const vector<Seg> &F){
    if(E.empty()) return F;
    if(F.empty()) return E;
    vector<ld> br;
    br.reserve((E.size()+F.size())*2);
    for(auto &s:E){ br.push_back(s.l); br.push_back(s.r); }
    for(auto &s:F){ br.push_back(s.l); br.push_back(s.r); }
    sort(br.begin(), br.end());
    vector<ld> xs; xs.reserve(br.size());
    for(ld v:br) if(xs.empty() || v-xs.back()>1e-14L) xs.push_back(v);
    vector<Seg> out;
    size_t ie=0, iff=0;
    for(size_t i=0;i+1<xs.size();i++){
        ld L=xs[i], R=xs[i+1];
        if(R-L<=1e-14L) continue;
        while(ie<E.size() && E[ie].r <= L+1e-13L) ie++;
        while(iff<F.size() && F[iff].r <= L+1e-13L) iff++;
        bool hasE = ie<E.size() && E[ie].l <= L+1e-12L && E[ie].r >= R-1e-12L;
        bool hasF = iff<F.size() && F[iff].l <= L+1e-12L && F[iff].r >= R-1e-12L;
        if(!hasE && !hasF) continue;
        if(!hasE){ appendSeg(out,F[iff].p,L,R); continue; }
        if(!hasF){ appendSeg(out,E[ie].p,L,R); continue; }
        const Prim &pe=E[ie].p, &pf=F[iff].p;
        vector<ld> roots=rootsBetween(pe,pf,L,R);
        vector<ld> pts; pts.reserve(roots.size()+2);
        pts.push_back(L); for(ld x:roots) pts.push_back(x); pts.push_back(R);
        for(size_t j=0;j+1<pts.size();j++){
            ld a=pts[j], b=pts[j+1];
            if(b-a<=1e-14L) continue;
            ld mid=(a+b)*0.5L;
            if(yval(pf,mid) > yval(pe,mid)) appendSeg(out,pf,a,b);
            else appendSeg(out,pe,a,b);
        }
    }
    return out;
}
static ld integratePrim(const Prim &p, ld l, ld r){
    if(p.type==1){
        return 0.5L*p.m*(r*r-l*l) + p.b*(r-l);
    }
    ld c=p.c, R=p.r;
    auto F=[&](ld x)->ld{
        ld t=x-c;
        if(t<-R) t=-R; if(t>R) t=R;
        ld v=max((ld)0.0L, R*R-t*t);
        ld ratio=t/R; if(ratio<-1) ratio=-1; if(ratio>1) ratio=1;
        return 0.5L*(t*sqrtl(v)+R*R*asinl(ratio));
    };
    return F(r)-F(l);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    cout<<fixed<<setprecision(2);
    while(T--){
        int N; ld alpha; cin>>N>>alpha;
        vector<ld> h(N+1), r(N);
        for(int i=0;i<=N;i++) cin>>h[i];
        for(int i=0;i<N;i++) cin>>r[i];
        ld cot=1.0L/tanl(alpha);
        vector<ld> zs(N+1), rad(N+1);
        ld z=h[0];
        for(int i=0;i<N;i++){
            zs[i]=z; rad[i]=r[i];
            z+=h[i+1];
        }
        zs[N]=z; rad[N]=0;
        vector<ld> centers(N+1);
        for(int i=0;i<=N;i++) centers[i]=zs[i]*cot;
        vector<Seg> env;
        for(int i=0;i<N;i++){
            vector<Seg> F=makePieces(centers[i],rad[i],centers[i+1],rad[i+1]);
            env=mergeEnv(env,F);
        }
        ld area=0;
        for(auto &s:env) area += 2.0L*integratePrim(s.p,s.l,s.r);
        cout<<area<<"\n";
    }
    return 0;
}
