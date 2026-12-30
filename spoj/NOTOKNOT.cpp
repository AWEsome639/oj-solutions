#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
struct V { ld x,y,z; };
static inline V add(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V sub(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V mul(V a,ld t){return {a.x*t,a.y*t,a.z*t};}
static inline V cross(V a,V b){return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};}
static inline ld dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline ld len(V a){return sqrtl(max((ld)0,dot(a,a)));}
static inline V norm(V a){ld l=len(a); return {a.x/l,a.y/l,a.z/l};}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    string line; getline(cin,line);
    mt19937_64 rng(88172645463325252ULL);
    auto rnd=[&](){ ld x=(ld)(rng()%2000001)/(ld)1000000 - 1.0L; return x; };
    auto readLoop=[&](){
        vector<V> pts;
        while(true){
            if(!getline(cin,line)) break;
            stringstream ss(line);
            vector<long long> a; long long x;
            while(ss>>x) a.push_back(x);
            if(a.empty()) continue;
            for(size_t i=0;i+2<a.size();i+=3) pts.push_back({(ld)a[i],(ld)a[i+1],(ld)a[i+2]});
            break;
        }
        return pts;
    };
    for(int tc=0;tc<T;tc++){
        vector<V> P=readLoop();
        vector<V> Q=readLoop();
        int p=P.size(), q=Q.size();
        int lk=0; bool ok=false;
        for(int att=0; att<300 && !ok; att++){
            V v=norm({rnd(),rnd(),rnd()});
            V u={1.0L,0.123456789L,0.7654321L};
            V e1=cross(u,v); if(len(e1)<1e-12L){continue;} e1=norm(e1); V e2=cross(v,e1);
            auto proj=[&](const V&a){ return pair<ld,ld>(dot(a,e1),dot(a,e2)); };
            vector<pair<ld,ld>> PP(p), QQ(q);
            for(int i=0;i<p;i++) PP[i]=proj(P[i]);
            for(int i=0;i<q;i++) QQ[i]=proj(Q[i]);
            int sum=0; bool deg=false;
            for(int i=0;i<p && !deg;i++){
                V a=P[i], b=P[(i+1)%p];
                ld ax=PP[i].first, ay=PP[i].second;
                ld bx=PP[(i+1)%p].first, by=PP[(i+1)%p].second;
                for(int j=0;j<q;j++){
                    V c=Q[j], d=Q[(j+1)%q];
                    ld cx=QQ[j].first, cy=QQ[j].second;
                    ld dx=QQ[(j+1)%q].first, dy=QQ[(j+1)%q].second;
                    auto ori=[&](ld ox,ld oy,ld px,ld py,ld qx,ld qy){ return (px-ox)*(qy-oy)-(py-oy)*(qx-ox); };
                    ld o1=ori(ax,ay,bx,by,cx,cy);
                    ld o2=ori(ax,ay,bx,by,dx,dy);
                    ld o3=ori(cx,cy,dx,dy,ax,ay);
                    ld o4=ori(cx,cy,dx,dy,bx,by);
                    ld scale=fabsl((bx-ax)*(dy-cy))+fabsl((by-ay)*(dx-cx))+1.0L;
                    if(fabsl(o1)<1e-12L*scale||fabsl(o2)<1e-12L*scale||fabsl(o3)<1e-12L*scale||fabsl(o4)<1e-12L*scale){ deg=true; break; }
                    if((o1>0)!=(o2>0) && (o3>0)!=(o4>0)){
                        ld rx=bx-ax, ry=by-ay, sx=dx-cx, sy=dy-cy;
                        ld den=rx*sy-ry*sx;
                        if(fabsl(den)<1e-18L){ deg=true; break; }
                        ld sP=((cx-ax)*sy-(cy-ay)*sx)/den;
                        ld tQ=((cx-ax)*ry-(cy-ay)*rx)/den;
                        V pp=add(a,mul(sub(b,a),sP));
                        V qq=add(c,mul(sub(d,c),tQ));
                        ld h=dot(sub(pp,qq),v);
                        ld z=dot(cross(sub(b,a),sub(d,c)),v);
                        ld mag=(len(sub(b,a))*len(sub(d,c))+1.0L);
                        if(fabsl(h)<1e-10L||fabsl(z)<1e-12L*mag){ deg=true; break; }
                        sum += (h*z>0?1:-1);
                    }
                }
            }
            if(deg) continue;
            if(sum%2!=0) continue;
            lk=sum/2; ok=true;
        }
        // fallback just output based on lk computed
        cout << (lk!=0 ? "Knot\n" : "Notknot\n");
    }
    return 0;
}
