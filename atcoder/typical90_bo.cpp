#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(){
  char buf[64]; int K;
  if(scanf("%s %d",buf,&K)!=2) return 0;
  ull v=0;
  for(int i=0;buf[i];i++) v=v*8+(ull)(buf[i]-'0');
  for(int it=0;it<K;it++){
    if(v==0) break;
    string d; ull t=v;
    while(t){ d.push_back((char)('0'+(int)(t%9))); t/=9; }
    for(size_t i=0;i<d.size();i++) if(d[i]=='8') d[i]='5';
    ull nv=0;
    for(int i=(int)d.size()-1;i>=0;i--) nv=nv*8+(ull)(d[i]-'0');
    v=nv;
  }
  if(v==0){ printf("0\n"); return 0; }
  string o;
  while(v){ o.push_back((char)('0'+(int)(v%8))); v/=8; }
  reverse(o.begin(),o.end());
  printf("%s\n",o.c_str());
  return 0;
}
