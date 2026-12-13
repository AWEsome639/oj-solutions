#include <bits/stdc++.h>
using namespace std;

struct P3{double x,y,z;};
P3 sub(P3 a,P3 b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
P3 cross(P3 a,P3 b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
double dot(P3 a,P3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
double len(P3 a){return sqrt(dot(a,a));}

struct P2{double x,y;};
bool cmp2(P2 a,P2 b){return a.x!=b.x?a.x<b.x:a.y<b.y;}
double cross2(P2 a,P2 b,P2 c){return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);}

int main(){
    P3 p0,p1,p2,light;
    cin>>p0.x>>p0.y>>p0.z;
    cin>>p1.x>>p1.y>>p1.z;
    cin>>p2.x>>p2.y>>p2.z;
    cin>>light.x>>light.y>>light.z;
    P3 n=cross(sub(p1,p0),sub(p2,p0));
    P3 e1=sub(p1,p0); double l1=len(e1);
    e1={e1.x/l1,e1.y/l1,e1.z/l1};
    P3 e2=cross(n,e1); double l2=len(e2);
    e2={e2.x/l2,e2.y/l2,e2.z/l2};
    int N; cin>>N;
    vector<P2> pts;
    for(int i=0;i<N;i++){
        P3 v; cin>>v.x>>v.y>>v.z;
        P3 d=sub(v,light);
        double dn=dot(n,d);
        double t= fabs(dn)<1e-12?0.0: dot(n,sub(p0,light))/dn;
        P3 q={light.x+t*d.x,light.y+t*d.y,light.z+t*d.z};
        P3 r=sub(q,p0);
        pts.push_back({dot(r,e1),dot(r,e2)});
    }
    sort(pts.begin(),pts.end(),cmp2);
    vector<P2> h;
    for(int i=0;i<N;i++){
        while(h.size()>=2&&cross2(h[h.size()-2],h.back(),pts[i])<=1e-12) h.pop_back();
        h.push_back(pts[i]);
    }
    int low=h.size();
    for(int i=N-2;i>=0;i--){
        while((int)h.size()>low&&cross2(h[h.size()-2],h.back(),pts[i])<=1e-12) h.pop_back();
        h.push_back(pts[i]);
    }
    h.pop_back();
    double area=0;
    int m=h.size();
    for(int i=0;i<m;i++){
        int j=(i+1)%m;
        area+=h[i].x*h[j].y-h[j].x*h[i].y;
    }
    area=fabs(area)/2.0;
    printf("%.2f\n",area);
    return 0;
}
// Time: O(n log n), Memory: O(n)
