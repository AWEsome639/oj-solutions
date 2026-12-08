// P1959 [JOI 2007 Final] 遗址
// N<=3000 个整点（坐标 0..5000），求以给定点为四个角、任意倾斜的最大正方形面积。
// 枚举两点作为正方形的一条边（向量 v=(dx,dy)），另两个角为 p_i+rot(v)、p_j+rot(v)，
// rot(v)=(-dy,dx)。用 5001x5001 布尔表 O(1) 查点，总复杂度 O(N^2)。
#include <cstdio>
#include <algorithm>
using namespace std;
static unsigned char in[5001][5001];
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    static int xs[3005], ys[3005];
    for(int i=0;i<n;i++){
        scanf("%d %d",&xs[i],&ys[i]);
        in[xs[i]][ys[i]]=1;
    }
    long long best=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            if(i==j) continue;
            int dx=xs[j]-xs[i], dy=ys[j]-ys[i];
            long long area=(long long)dx*dx+(long long)dy*dy;
            if(area<=best) continue;
            int x3=xs[i]-dy, y3=ys[i]+dx;
            int x4=xs[j]-dy, y4=ys[j]+dx;
            if(x3<0||x3>5000||y3<0||y3>5000) continue;
            if(x4<0||x4>5000||y4<0||y4>5000) continue;
            if(in[x3][y3] && in[x4][y4]) best=area;
        }
    }
    printf("%lld\n", best);
    return 0;
}
