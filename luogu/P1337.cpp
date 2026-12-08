#include <cstdio>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;
int n;
vector<double> x,y,w;
double calc(double px,double py){
    double s=0;
    for(int i=0;i<n;i++){
        double dx=px-x[i], dy=py-y[i];
        s += sqrt(dx*dx+dy*dy)*w[i];
    }
    return s;
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    x.assign(n,0); y.assign(n,0); w.assign(n,0);
    double sx=0, sy=0, sw=0;
    for(int i=0;i<n;i++){
        if(scanf("%lf %lf %lf",&x[i],&y[i],&w[i])!=3) return 0;
        sx+=x[i]*w[i]; sy+=y[i]*w[i]; sw+=w[i];
    }
    double px=sx/sw, py=sy/sw;   // 加权重心作为起点
    double best=calc(px,py);
    // 模拟退火
    double T=10000.0;
    srand(20070911);
    while(T>1e-7){
        double nx=px+(rand()*2.0/RAND_MAX-1)*T;
        double ny=py+(rand()*2.0/RAND_MAX-1)*T;
        double cur=calc(nx,ny);
        if(cur<best || exp((best-cur)/T) > (rand()*1.0/RAND_MAX)){
            px=nx; py=ny; best=cur;
        }
        T*=0.9995;
    }
    printf("%.3f %.3f\n", px, py);
    return 0;
}
