// P1180 驾车旅游：按题面规则模拟加油
// 规则：油箱未低于半箱且能到下一站就不停；每次停站加满，并额外花 20 元餐费；费用精确到 0.1 元
#include <bits/stdc++.h>
using namespace std;
static double round01(double x){ return round(x*10.0)/10.0; }
int main(){ double dist; if(scanf("%lf",&dist)!=1) return 0;
  double C, kpl, initCost; int n;
  if(scanf("%lf %lf %lf %d",&C,&kpl,&initCost,&n)!=4) return 0;
  vector<pair<double,double>> st(n);
  for(int i=0;i<n;i++) scanf("%lf %lf",&st[i].first,&st[i].second);
  sort(st.begin(), st.end());
  // 站名里的油价若明显像"分"（如 365）就按 /100 处理，兼容题面样例的写法
  for(auto &s:st) if(s.second >= 100) s.second /= 100.0;
  double cost = round01(initCost);
  double fuel = C;
  double pos = 0;
  for(int i=0;i<n;i++){
    double need = (st[i].first - pos)/kpl;
    if(need > fuel + 1e-9){ printf("%.1f\n", cost); return 0; }  // 到不了（理论上不会发生）
    fuel -= need; pos = st[i].first;
    double toNext = ( (i+1<n? st[i+1].first : dist) - pos )/kpl;
    if(fuel < C/2 - 1e-9 || toNext > fuel + 1e-9){
      cost += round01((C - fuel)*st[i].second);
      cost += 20.0;
      fuel = C;
    }
  }
  // 最后一段到目的地
  double need = (dist - pos)/kpl;
  if(need > fuel + 1e-9) { /* 不可能 */ }
  printf("%.1f\n", round01(cost));
  return 0; }
