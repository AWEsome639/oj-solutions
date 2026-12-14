#include <bits/stdc++.h>
using namespace std;
struct P { double x,y; };
bool cmpX(const P&a,const P&b){ return a.x<b.x; }
double dist2(const P&a,const P&b){ double dx=a.x-b.x, dy=a.y-b.y; return dx*dx+dy*dy; }

double closest(vector<P>& p, int l, int r){
    if(r-l<=1) return 1e300;
    int mid=(l+r)/2;
    double mx=p[mid].x;
    double d=min(closest(p,l,mid), closest(p,mid,r));
    vector<P> strip;
    for(int i=l;i<r;i++){
        double dx=p[i].x-mx;
        if(dx*dx<d) strip.push_back(p[i]);
    }
    sort(strip.begin(),strip.end(),[](const P&a,const P&b){return a.y<b.y;});
    for(int i=0;i<(int)strip.size();i++)
        for(int j=i+1;j<(int)strip.size();j++){
            double dy=strip[j].y-strip[i].y;
            if(dy*dy>=d) break;
            d=min(d,dist2(strip[i],strip[j]));
        }
    return d;
}

double cross(const P&o,const P&a,const P&b){
    return (a.x-o.x)*(b.y-o.y)-(a.y-o.y)*(b.x-o.x);
}
vector<P> convexHull(vector<P> p){
    sort(p.begin(),p.end(),[](const P&a,const P&b){
        if(a.x!=b.x) return a.x<b.x; return a.y<b.y;
    });
    int n=p.size();
    if(n<=2) return p;
    vector<P> h(2*n);
    int k=0;
    for(int i=0;i<n;i++){
        while(k>=2 && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    int lower=k+1;
    for(int i=n-2;i>=0;i--){
        while(k>=lower && cross(h[k-2],h[k-1],p[i])<=0) k--;
        h[k++]=p[i];
    }
    h.resize(k-1);
    return h;
}
double diameter(const vector<P>& h){
    int m=h.size();
    if(m==1) return 0;
    if(m==2) return dist2(h[0],h[1]);
    double ans=0;
    int j=1;
    for(int i=0;i<m;i++){
        int ni=(i+1)%m;
        while(fabs(cross(h[i],h[ni],h[(j+1)%m])) > fabs(cross(h[i],h[ni],h[j])))
            j=(j+1)%m;
        ans=max(ans,dist2(h[i],h[j]));
        ans=max(ans,dist2(h[ni],h[j]));
    }
    return ans;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<P> p(n);
    for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y;
    if(n<=1){ printf("0.00 0.00\n"); return 0; }
    sort(p.begin(),p.end(),cmpX);
    double dmin=closest(p,0,n);
    vector<P> h=convexHull(p);
    double dmax=diameter(h);
    printf("%.2f %.2f\n", sqrt(dmin), sqrt(dmax));
    return 0;
}
// Time: O(n log^2 n), Memory: O(n)
