#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve(1<<20);
 while(T--){int n,a,b;scanf("%d %d %d",&n,&a,&b);a--;b--;
  if(n%2==1||(a+b)%2==0){out+="No\n";continue;}
  vector<string> s1,s2;string block;
  for(int it=0;it<n/2-1;it++){
   block=string(n-1,'R')+"D"+string(n-1,'L')+"D";
   if(a>=2){s1.push_back(block);a-=2;}
   else{reverse(block.begin(),block.end());s2.push_back(block);}
  }
  for(int it=0;it<n/2-1;it++){
   block="DRUR";
   if(b>=2){s1.push_back(block);b-=2;}
   else{reverse(block.begin(),block.end());s2.push_back(block);}
  }
  if(a==0&&b==1)s1.push_back("DR");else s1.push_back("RD");
  out+="Yes\n";for(size_t i=0;i<s1.size();i++)out+=s1[i];for(int i=(int)s2.size()-1;i>=0;i--)out+=s2[i];out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
