#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
int main(){
    int n,d;
    if(scanf("%d %d",&n,&d)!=2)return 0;
    vector<pair<double,double>> seg;
    for(int i=0;i<n;i++){
        double x,y; if(scanf("%lf %lf",&x,&y)!=2) return 0;
        if(y>d){ printf("-1\n"); return 0; }
        double r=sqrt((double)d*d - y*y);
        seg.push_back({x-r, x+r});
    }
    sort(seg.begin(), seg.end(), [](const pair<double,double>&a,const pair<double,double>&b){
        return a.second < b.second;
    });
    int cnt=0;
    double last=-1e18;
    for(auto&s:seg){
        if(s.first>last+1e-9){ cnt++; last=s.second; }
    }
    printf("%d\n", cnt);
    return 0;
}
