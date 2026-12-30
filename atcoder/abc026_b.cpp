#include <cstdio>
#include <vector>
#include <algorithm>
#include <cmath>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    std::vector<int> r(n);
    for(int i=0;i<n;i++) if(scanf("%d",&r[i])!=1) return 0;
    std::sort(r.begin(),r.end(),[](int x,int y){return x>y;});
    long long s=0;
    for(int i=0;i<n;i++){
        long long v=(long long)r[i]*r[i];
        s += (i%2==0)? v : -v;
    }
    printf("%.10f\n", (double)s*acos(-1.0));
    return 0;
}
