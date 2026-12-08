// P15351 [COCI 2025/2026 #4] 战斧牛排：n×n 零矩阵，q 次「前缀列 +1,2,3...」「后缀列」「后缀行」累加，
// 求最终矩阵极差。每个格子的值 = rowAdd[r] + colAdd[c]，故极差 = (maxRow+maxCol) - (minRow+minCol)。
// 列/行上的累加是关于位置的分段线性函数，只需在 O(q) 个候选位置求值（排序 + 前缀和 + 二分）。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// 对每组 x：给定位置 p（1-based），返回 Σ_{x >= p} (x - p + 1)
static ll contrib(const vector<ll>& xs, const vector<ll>& preSum, ll p){
  auto it = lower_bound(xs.begin(), xs.end(), p);
  int idx = (int)(it - xs.begin());
  int cnt = (int)xs.size() - idx;
  if(cnt <= 0) return 0;
  ll sumx = preSum.back() - preSum[idx];   // xs[idx..] 的和（preSum[i] = 前 i 个和）
  return sumx + (ll)cnt - p*(ll)cnt;
}
int main(){ ll n; int q; if(scanf("%lld %d",&n,&q)!=2) return 0;
  vector<ll> L, R, D;
  for(int i=0;i<q;i++){ char s[4]; ll x; scanf("%s %lld",s,&x);
    if(s[0]=='L') L.push_back(x);
    else if(s[0]=='R') R.push_back(x);
    else D.push_back(x);
  }
  sort(L.begin(), L.end()); sort(R.begin(), R.end()); sort(D.begin(), D.end());
  auto pref=[&](const vector<ll>& v){ vector<ll> p(v.size()+1,0); for(size_t i=0;i<v.size();i++) p[i+1]=p[i]+v[i]; return p; };
  auto pL=pref(L), pR=pref(R), pD=pref(D);
  // 列 c 的累加 = L 部分 + R 部分（R x 作用于列 n-x+1，等价 x >= n-c+1）
  auto colAdd=[&](ll c){
    ll res = contrib(L,pL,c);
    // R: 对 x >= n-c+1 贡献 (x - (n-c+1) + 1)
    res += contrib(R,pR, n-c+1);
    return res;
  };
  auto rowAdd=[&](ll r){ return contrib(D,pD, n-r+1); };
  // 候选位置：1、n，以及各组的临界点（x、n-x+1 及其 ±1）
  vector<ll> cands={1, n};
  auto addC=[&](ll v){ if(v>=1 && v<=n){ cands.push_back(v); if(v>1) cands.push_back(v-1); if(v<n) cands.push_back(v+1); } };
  for(ll x:L){ addC(x); addC(n-x+1); }
  for(ll x:R){ addC(n-x+1); addC(x); }
  for(ll x:D){ addC(n-x+1); addC(x); }
  sort(cands.begin(), cands.end()); cands.erase(unique(cands.begin(), cands.end()), cands.end());
  ll maxC=LLONG_MIN, minC=LLONG_MAX, maxR=LLONG_MIN, minR=LLONG_MAX;
  for(ll c:cands){ ll v=colAdd(c); maxC=max(maxC,v); minC=min(minC,v); }
  for(ll r:cands){ ll v=rowAdd(r); maxR=max(maxR,v); minR=min(minR,v); }
  printf("%lld\n", (maxR+maxC)-(minR+minC));
  return 0; }
