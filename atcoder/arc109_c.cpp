#include <cstdio>
#include <string>
#include <vector>
#include <iostream>
char win(char a,char b){if(a==b)return a;if(a=='R')return b=='S'?'R':'P';if(a=='P')return b=='R'?'P':'S';return b=='P'?'S':'R';}
int main(){int n,k;std::string s;std::cin>>n>>k>>s;
std::vector<char> cur(s.begin(),s.end());
long long off=1;
for(int j=0;j<k;j++){
  std::vector<char> nxt(n);
  for(int i=0;i<n;i++)nxt[i]=win(cur[i],cur[(int)((i+off)%n)]);
  cur=nxt;off=off*2%n;
}
printf("%c\n",cur[0]);return 0;}