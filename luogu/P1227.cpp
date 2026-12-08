#include <cstdio>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    double sx=0, sy=0;
    for(int i=0;i<n;i++){
        double x,y; if(scanf("%lf %lf",&x,&y)!=2) return 0;
        sx+=x; sy+=y;
    }
    printf("V.I.P. should stay at (%.1f,%.1f).\n", sx/n, sy/n);
    return 0;
}
