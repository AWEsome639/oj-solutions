// P1620 漂亮字串：O 连续段 <= maxO、X 连续段 <= maxX，O 用 <= countO、X 用 <= countX，求最长串
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll solve(ll cntO,ll cntX,ll maxO,ll maxX){
  if(maxO==0 && maxX==0) return 0;
  if(maxO==0) return min(cntX, maxX);
  if(maxX==0) return min(cntO, maxO);
  // 用尽 O：需要分成 b 段 O，段间至少 1 个 X，X 可放在 b+1 个槽里
  ll b = (cntO + maxO - 1)/maxO;
  ll best = 0;
  if(cntX >= b-1) best = max(best, cntO + min(cntX, (b+1)*maxX));
  // 用尽 X（对称）
  ll d = (cntX + maxX - 1)/maxX;
  if(cntO >= d-1) best = max(best, cntX + min(cntO, (d+1)*maxO));
  return best;
}
int main(){ ll cntO,cntX,maxO,maxX;
  while(cin>>cntO>>cntX>>maxO>>maxX){
    cout<<solve(cntO,cntX,maxO,maxX)<<"\n";
  }
  return 0; }
