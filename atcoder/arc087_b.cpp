#include <bits/stdc++.h>
using namespace std;
int main(){string s;int x,y;cin>>s>>x>>y;
 vector<int>seg;int c=0;
 for(char ch:s){if(ch=='F')c++;else{seg.push_back(c);c=0;}}
 seg.push_back(c);
 int off=8000;
 vector<char>xs(16005,0),ys(16005,0);
 xs[off]=1;
 int first=seg[0];xs[off]=0;
 if(first<=8000)xs[off+first]=1;
 vector<int>cx,cx2;cx.push_back(first);
 vector<char>nx(16005,0),ny(16005,0);
 // x segments: index 0,2,4... ; y segments: 1,3,5...
 vector<char>cur(16005,0),nxt(16005,0);
 cur[off]=0;cur[off+first]=1;
 for(size_t k=2;k<seg.size();k+=2){fill(nxt.begin(),nxt.end(),0);int d=seg[k];
  for(int v=0;v<16005;v++)if(cur[v]){if(v+d<16005)nxt[v+d]=1;if(v-d>=0)nxt[v-d]=1;}
  cur=nxt;}
 vector<char>cury(16005,0),nxty(16005,0);cury[off]=1;
 for(size_t k=1;k<seg.size();k+=2){fill(nxty.begin(),nxty.end(),0);int d=seg[k];
  for(int v=0;v<16005;v++)if(cury[v]){if(v+d<16005)nxty[v+d]=1;if(v-d>=0)nxty[v-d]=1;}
  cury=nxty;}
 int xi=off+x,yi=off+y;
 bool okx=(xi>=0&&xi<16005&&cur[xi]),oky=(yi>=0&&yi<16005&&cury[yi]);
 printf("%s\n",(okx&&oky)?"Yes":"No");
 return 0;}
