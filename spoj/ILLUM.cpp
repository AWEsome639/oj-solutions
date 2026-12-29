#include <bits/stdc++.h>
using namespace std;
struct V {
    double x,y,z;
    V(double x=0,double y=0,double z=0):x(x),y(y),z(z){}
    V operator+(const V&o)const{return V(x+o.x,y+o.y,z+o.z);}
    V operator-(const V&o)const{return V(x-o.x,y-o.y,z-o.z);}
    V operator*(double k)const{return V(x*k,y*k,z*k);}
};
static inline double dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x);}
static inline double norm(V a){return sqrt(dot(a,a));}
struct Cube {
    V C, e[3], u[3];
    double L;
};
static Cube makeCube(const V p[4]) {
    // find corner among 4 points with three mutually orthogonal equal-length edges
    int best=-1; double bestErr=1e300;
    for (int c=0;c<4;c++) {
        V es[3]; int k=0;
        for (int j=0;j<4;j++) if(j!=c) es[k++]=p[j]-p[c];
        double l0=norm(es[0]);
        if(l0<1e-12) continue;
        double d12=dot(es[0],es[1])/(l0*l0), d13=dot(es[0],es[2])/(l0*l0), d23=dot(es[1],es[2])/(l0*l0);
        double l1=norm(es[1])/l0-1.0, l2=norm(es[2])/l0-1.0;
        double err=fabs(d12)+fabs(d13)+fabs(d23)+fabs(l1)+fabs(l2);
        if(err<bestErr){bestErr=err;best=c;}
    }
    Cube cb;
    if(best<0) best=0;
    cb.C=p[best];
    int k=0;
    for(int j=0;j<4;j++) if(j!=best) cb.e[k++]=p[j]-p[best];
    cb.L=norm(cb.e[0]);
    for(int i=0;i<3;i++) cb.u[i]=cb.e[i]*(1.0/cb.L);
    return cb;
}
static V toLocal(const V& X, const Cube& cb) {
    V d=X-cb.C;
    V c0=cross(cb.e[1],cb.e[2]);
    double det=dot(cb.e[0],c0);
    return V(dot(d,c0)/det, dot(d,cross(cb.e[2],cb.e[0]))/det, dot(d,cross(cb.e[0],cb.e[1]))/det);
}
static V fromLocal(const V& y, const Cube& cb) {
    return cb.C + cb.e[0]*y.x + cb.e[1]*y.y + cb.e[2]*y.z;
}
struct HalfSpace { V n; double c; };
static vector<HalfSpace> buildCone(const V& l) {
    vector<HalfSpace> cons;
    // visible faces of unit cube [0,1]^3
    double lc[3]={l.x,l.y,l.z};
    for(int d=0;d<3;d++) {
        if(lc[d] < 0.0) {
            V n(0,0,0);
            if(d==0)n.x=-1; else if(d==1)n.y=-1; else n.z=-1;
            cons.push_back({n,0.0});
        } else if(lc[d] > 1.0) {
            V n(0,0,0);
            if(d==0)n.x=1; else if(d==1)n.y=1; else n.z=1;
            cons.push_back({n,1.0});
        }
    }
    V verts[8]; int vi=0;
    for(int a=0;a<2;a++)for(int b=0;b<2;b++)for(int c=0;c<2;c++) verts[vi++]=V(a,b,c);
    for(int d=0;d<3;d++) {
        int o1=-1,o2=-1;
        for(int k=0;k<3;k++) if(k!=d){ if(o1<0)o1=k; else o2=k; }
        for(int a=0;a<2;a++)for(int b=0;b<2;b++) {
            double P[3]={0,0,0}, Q[3]={0,0,0};
            P[o1]=a; P[o2]=b; P[d]=0;
            Q[o1]=a; Q[o2]=b; Q[d]=1;
            V pv(P[0],P[1],P[2]), qv(Q[0],Q[1],Q[2]);
            V m=cross(pv-l, qv-l);
            double nm=norm(m);
            if(nm < 1e-14) continue;
            double mx=-1e300, mn=1e300;
            for(int k=0;k<8;k++){ double v=dot(m,verts[k]-l); mx=max(mx,v); mn=min(mn,v); }
            double scale=fmax(1.0, max(fabs(mx),fabs(mn)));
            if(mx <= 1e-10*scale) {
                // keep
            } else if(mn >= -1e-10*scale) {
                m=m*(-1.0);
            } else continue;
            cons.push_back({m, dot(m,l)});
        }
    }
    return cons;
}
static double polygonArea(const vector<V>& poly) {
    if(poly.size()<3) return 0.0;
    V sum(0,0,0);
    V p0=poly[0];
    for(size_t i=1;i+1<poly.size();i++) sum=sum+cross(poly[i]-p0, poly[i+1]-p0);
    return 0.5*norm(sum);
}
static vector<V> clipPoly(const vector<V>& poly, const HalfSpace& hs) {
    vector<V> out;
    if(poly.empty()) return out;
    int n=poly.size();
    double scale=fmax(1.0, fabs(hs.c));
    double eps=1e-9*scale;
    for(int i=0;i<n;i++) {
        V A=poly[i], B=poly[(i+1)%n];
        double fa=dot(hs.n,A)-hs.c;
        double fb=dot(hs.n,B)-hs.c;
        bool ina=fa<=eps, inb=fb<=eps;
        if(ina) out.push_back(A);
        if(ina!=inb) {
            double t=fa/(fa-fb);
            out.push_back(A+(B-A)*t);
        }
    }
    return out;
}
static double shadowArea(const Cube& A, const Cube& B, const V& light) {
    V l=toLocal(light,A);
    vector<HalfSpace> cons=buildCone(l);
    // target B in A-local unit coords
    V CBl=toLocal(B.C,A);
    V f[3];
    for(int k=0;k<3;k++) {
        V pk=B.C+B.e[k];
        f[k]=toLocal(pk,A)-CBl;
    }
    // light in B-local coords to select visible faces of B
    V lB=toLocal(light,B);
    double lBc[3]={lB.x,lB.y,lB.z};
    double total=0.0;
    for(int d=0;d<3;d++) {
        int o1=-1,o2=-1;
        for(int k=0;k<3;k++) if(k!=d){ if(o1<0)o1=k; else o2=k; }
        for(int bit=0;bit<2;bit++) {
            bool visible;
            if(bit==0) visible = lBc[d] < 0.0;
            else visible = lBc[d] > 1.0;
            if(!visible) continue;
            vector<V> quad;
            int signs[4][2]={{0,0},{1,0},{1,1},{0,1}};
            for(int t=0;t<4;t++) {
                V v=CBl;
                if(bit) v=v+f[d];
                if(signs[t][0]) v=v+f[o1];
                if(signs[t][1]) v=v+f[o2];
                quad.push_back(v);
            }
            for(const auto& hs: cons) {
                quad=clipPoly(quad,hs);
                if(quad.size()<3) break;
            }
            if(quad.size()>=3) {
                vector<V> orig; orig.reserve(quad.size());
                for(const auto& q: quad) orig.push_back(fromLocal(q,A));
                total+=polygonArea(orig);
            }
        }
    }
    return total;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double lx,ly,lz;
    cout<<fixed<<setprecision(3);
    while(cin>>lx>>ly>>lz) {
        V p1[4],p2[4];
        for(int i=0;i<4;i++) cin>>p1[i].x>>p1[i].y>>p1[i].z;
        for(int i=0;i<4;i++) cin>>p2[i].x>>p2[i].y>>p2[i].z;
        V light(lx,ly,lz);
        Cube A=makeCube(p1), B=makeCube(p2);
        double ab=shadowArea(A,B,light);
        double ba=shadowArea(B,A,light);
        double eps=1e-7;
        if(ab>eps && ab>=ba) cout<<"2 "<<ab<<"\n";
        else if(ba>eps) cout<<"1 "<<ba<<"\n";
        else cout<<"-1\n";
    }
    return 0;
}
