// P1465 [USACO2.2] 序言页码 Preface Numbering：1..N 全部写成罗马数字，统计各字母出现次数
// 按 I,V,X,L,C,D,M 的顺序输出出现过的字母及其次数
#include <bits/stdc++.h>
using namespace std;
static string roman(int x){
  static const pair<int,string> tbl[] = {
    {1000,"M"},{900,"CM"},{500,"D"},{400,"CD"},{100,"C"},{90,"XC"},
    {50,"L"},{40,"XL"},{10,"X"},{9,"IX"},{5,"V"},{4,"IV"},{1,"I"}
  };
  string s;
  for(auto &p:tbl) while(x>=p.first){ s+=p.second; x-=p.first; }
  return s;
}
int main(){ int N; if(scanf("%d",&N)!=1) return 0;
  map<char,int> cnt;
  for(int x=1;x<=N;x++) for(char c:roman(x)) cnt[c]++;
  string order="IVXLCDM";
  for(char c:order) if(cnt[c]>0) printf("%c %d\n", c, cnt[c]);
  return 0; }
