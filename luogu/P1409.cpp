#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    // f[k][i]：队列 k 人、你在第 i 位时的获胜概率
    vector<vector<double>> f(n+1, vector<double>(n+1,0));
    f[1][1]=1.0;
    for(int k=2;k<=n;k++){
        // f[k][i] = a_i*f[k][1] + b_i
        vector<double> a(k+1,0), b(k+1,0);
        a[1]=1.0; b[1]=0.0;
        for(int i=2;i<=k;i++){
            a[i]=0.5*a[i-1];
            b[i]=0.5*b[i-1] + (1.0/3.0)*f[k-1][i-1];
        }
        // f[k][1] = 1/6 + 0.5*f[k][k]
        f[k][1] = (1.0/6.0 + 0.5*b[k]) / (1.0 - 0.5*a[k]);
        for(int i=2;i<=k;i++) f[k][i] = a[i]*f[k][1] + b[i];
    }
    printf("%.9f\n", f[n][m]);
    return 0;
}
