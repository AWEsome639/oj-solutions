#include <cstdio>
#include <vector>
#include <algorithm>
static bool cover(std::vector<double> v,double lo,double hi,double w){
    int n=(int)v.size();
    if(n==0)return false;
    std::vector<std::pair<double,double> > seg;
    for(int i=0;i<n;i++){
        double a=v[i]-w/2.0,b=v[i]+w/2.0;
        if(a<lo)a=lo;
        if(b>hi)b=hi;
        if(b>=a)seg.push_back(std::make_pair(a,b));
    }
    if(seg.empty())return false;
    std::sort(seg.begin(),seg.end());
    double cur=lo;
    for(size_t i=0;i<seg.size();i++){
        if(seg[i].first>cur+1e-9)return false;
        if(seg[i].second>cur)cur=seg[i].second;
        if(cur>=hi-1e-9)return true;
    }
    return cur>=hi-1e-9;
}
int main(){
    while(1){
        int nx,ny;double w;
        if(scanf("%d %d %lf",&nx,&ny,&w)!=3)break;
        if(nx==0&&ny==0&&w==0.0)break;
        std::vector<double> xs(nx),ys(ny);
        for(int i=0;i<nx;i++)scanf("%lf",&xs[i]);
        for(int i=0;i<ny;i++)scanf("%lf",&ys[i]);
        bool ok=cover(xs,0.0,75.0,w)&&cover(ys,0.0,100.0,w);
        printf("%s\n",ok?"YES":"NO");
    }
    return 0;
}
