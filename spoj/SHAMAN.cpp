#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x,y; bool operator<(const Pt&o)const{return x!=o.x?x<o.x:y<o.y;} bool operator==(const Pt&o)const{return x==o.x&&y==o.y;} };
static long long cross(const Pt&a,const Pt&b,const Pt&c){ return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x); }
static vector<Pt> convexHull(vector<Pt> p){
    sort(p.begin(),p.end()); p.erase(unique(p.begin(),p.end()),p.end());
    if(p.size()<=1) return p;
    vector<Pt> h;
    for(auto& pt:p){ while(h.size()>=2 && cross(h[h.size()-2],h.back(),pt)<=0) h.pop_back(); h.push_back(pt); }
    size_t lower=h.size();
    for(int i=(int)p.size()-2;i>=0;i--){ while(h.size()>lower && cross(h[h.size()-2],h.back(),p[i])<=0) h.pop_back(); h.push_back(p[i]); }
    h.pop_back();
    return h;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    cout<<fixed<<setprecision(1);
    while(T--){
        int n; cin>>n;
        vector<Pt> pts(n);
        for(auto&p:pts) cin>>p.x>>p.y;
        vector<Pt> H=convexHull(pts);
        int h=H.size();
        if(h<3){ cout<<"0.0\n"; continue; }
        if(h==3){
            long long area2=llabs(cross(H[0],H[1],H[2]));
            long long minSub=LLONG_MAX;
            for(auto&p:pts){
                bool isHull=false;
                for(int i=0;i<3;i++) if(p.x==H[i].x && p.y==H[i].y) isHull=true;
                if(isHull) continue;
                for(int i=0;i<3;i++){
                    long long a=llabs(cross(H[i],H[(i+1)%3],p));
                    minSub=min(minSub,a);
                }
            }
            long long best2 = (minSub==LLONG_MAX)? area2 : (area2-minSub);
            cout<<(double)best2/2.0<<"\n";
            continue;
        }
        vector<Pt> P(2*h);
        for(int i=0;i<2*h;i++) P[i]=H[i%h];
        long long best=0;
        for(int i=0;i<h;i++){
            int k=i+1;
            int l=i+2;
            for(int j=i+2;j<=i+h-2;j++){
                if(k>=j) k=j-1;
                while(k+1<j){
                    long long v1=cross(P[k],P[j],P[i]); // check positive/absolute
                    // use absolute area for triangle (i,k,j)
                    long long cur=llabs(cross(P[i],P[k],P[j]));
                    long long nxt=llabs(cross(P[i],P[k+1],P[j]));
                    if(nxt>=cur) k++; else break;
                }
                if(l<=j) l=j+1;
                while(l+1<i+h){
                    long long cur=llabs(cross(P[i],P[j],P[l]));
                    long long nxt=llabs(cross(P[i],P[j],P[l+1]));
                    if(nxt>=cur) l++; else break;
                }
                long long a1=llabs(cross(P[i],P[k],P[j]));
                long long a2=llabs(cross(P[i],P[j],P[l]));
                best=max(best,a1+a2);
            }
        }
        cout<<(double)best/2.0<<"\n";
    }
    return 0;
}
