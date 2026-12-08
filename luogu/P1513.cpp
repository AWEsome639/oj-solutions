// P1513 绕钉子的长绳子：钉子组成凸多边形，绳子长度 = 多边形周长 + 2πR
#include <bits/stdc++.h>
using namespace std;
int main(){ int N; double R; if(scanf("%d %lf",&N,&R)!=2) return 0;
  vector<double> x(N), y(N);
  for(int i=0;i<N;i++) scanf("%lf %lf",&x[i],&y[i]);
  double len=0;
  for(int i=0;i<N;i++){
    int j=(i+1)%N;
    len += hypot(x[i]-x[j], y[i]-y[j]);
  }
  len += 2*M_PI*R;
  printf("%.2f\n", len);
  return 0; }
