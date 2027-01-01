#include <bits/stdc++.h>
using namespace std;

int a[4], b[4];
int w[4], h[4];
int WX[16], WY[16], nx, ny;
int px[4], py[4];
int bestA = INT_MAX;
set<pair<int,int>> dims;
int ord[4];

/* ---------- slicing layouts (guillotine), gives upper bound + dims ---------- */
vector<pair<int,int>> sliceDP[16];


void buildSlice(){
  for (int m = 0; m < 16; m++) sliceDP[m].clear();
  for (int i = 0; i < 4; i++){
    set<pair<int,int>> s;
    s.insert({a[i], b[i]});
    s.insert({b[i], a[i]});
    for (auto &p : s) sliceDP[1<<i].push_back(p);
  }
  for (int m = 1; m < 16; m++){
    if ((m & (m-1)) == 0) continue;
    set<pair<int,int>> s;
    for (int sub = (m-1)&m; sub; sub = (sub-1)&m){
      int other = m ^ sub;
      if (!other) continue;
      if (sub > other) continue;             // each split once
      for (auto &p : sliceDP[sub]) for (auto &q : sliceDP[other]){
        s.insert({p.first + q.first, max(p.second, q.second)});
        s.insert({max(p.first, q.first), p.second + q.second});
      }
    }
    for (auto &p : s) sliceDP[m].push_back(p);
  }
}

void considerDims(int W, int H){
  int ar = W*H;
  if (ar < bestA){ bestA = ar; dims.clear(); }
  if (ar == bestA) dims.insert({min(W,H), max(W,H)});
}

/* ---------- compacted-layout DFS over subset-sum coordinates ---------- */
void dfs(int idx, int maxx, int maxy, int minx, int miny){
  if ((long long)(maxx - minx) * (maxy - miny) > bestA) return;
  if (idx == 4){
    considerDims(maxx - minx, maxy - miny);
    return;
  }
  int r = ord[idx];
  for (int p = 0; p < nx; p++){
    int x = WX[p];
    for (int q = 0; q < ny; q++){
      int y = WY[q];
      bool bad = false;
      for (int j = 0; j < idx && !bad; j++){
        int s = ord[j];
        if (x < px[j] + w[s] && px[j] < x + w[r] && y < py[j] + h[s] && py[j] < y + h[r]) bad = true;
      }
      if (bad) continue;
      px[idx] = x; py[idx] = y;
      dfs(idx + 1, max(maxx, x + w[r]), max(maxy, y + h[r]), min(minx, x), min(miny, y));
    }
  }
}

int main(){
  for (int i = 0; i < 4; i++){ if (scanf("%d %d", &a[i], &b[i]) != 2) return 0; }
  buildSlice();
  for (auto &p : sliceDP[15]) considerDims(p.first, p.second);

  for (int mask = 0; mask < 16; mask++){
    for (int i = 0; i < 4; i++){
      if (mask >> i & 1){ w[i] = b[i]; h[i] = a[i]; } else { w[i] = a[i]; h[i] = b[i]; }
    }
    // subset sums of widths / heights
    set<int> xs, ys;
    xs.insert(0); ys.insert(0);
    for (int i = 0; i < 4; i++){
      vector<int> addx, addy;
      for (int v : xs) addx.push_back(v + w[i]);
      for (int v : ys) addy.push_back(v + h[i]);
      for (int v : addx) xs.insert(v);
      for (int v : addy) ys.insert(v);
    }
    nx = 0; for (int v : xs) WX[nx++] = v;
    ny = 0; for (int v : ys) WY[ny++] = v;
    // order rects by decreasing area
    for (int i = 0; i < 4; i++) ord[i] = i;
    sort(ord, ord + 4, [](int p, int q){ return w[p]*h[p] > w[q]*h[q]; });
    dfs(0, 0, 0, 0, 0);
  }
  printf("%d\n", bestA);
  for (auto &p : dims) printf("%d %d\n", p.first, p.second);
  return 0;
}
