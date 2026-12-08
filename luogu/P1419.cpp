#include <cstdio>
#include <vector>
#include <deque>
#include <algorithm>
using namespace std;
int n,S,T;
vector<double> a, pre;
bool check(double x){
    pre.assign(n+1,0);
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]+a[i-1]-x;
    deque<int> dq;
    for(int j=S;j<=n;j++){
        int add=j-S;
        while(!dq.empty() && pre[dq.back()]>=pre[add]) dq.pop_back();
        dq.push_back(add);
        int lo=j-T;
        while(!dq.empty() && dq.front()<lo) dq.pop_front();
        if(!dq.empty() && pre[j]-pre[dq.front()]>=0) return true;
    }
    return false;
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    if(scanf("%d %d",&S,&T)!=2)return 0;
    a.assign(n,0);
    double mn=1e18,mx=-1e18;
    for(int i=0;i<n;i++){ if(scanf("%lf",&a[i])!=1) return 0; mn=min(mn,a[i]); mx=max(mx,a[i]); }
    double lo=mn, hi=mx;
    for(int it=0;it<70;it++){
        double mid=(lo+hi)/2;
        if(check(mid)) lo=mid; else hi=mid;
    }
    printf("%.3f\n", lo);
    return 0;
}
