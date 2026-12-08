#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,k,c,w;
    if(scanf("%d %d %d %d",&n,&k,&c,&w)!=4)return 0;
    vector<int> tp(n), x(n);
    for(int i=0;i<n;i++){ if(scanf("%d %d",&tp[i],&x[i])!=2) return 0; }
    double kp = 1.0 - 0.01*k;
    double cp = 1.0 + 0.01*c;
    // f[i]：从第 i 个星球开始（此时 p=1）能得到的最大收益；收益对 p 线性
    double f=0;   // f[n]
    for(int i=n-1;i>=0;i--){
        double take;
        if(tp[i]==1) take = x[i] + kp*f;      // 开采
        else         take = -x[i] + cp*f;     // 维修
        if(take>f) f=take;
    }
    printf("%.2f\n", w*f);
    return 0;
}
