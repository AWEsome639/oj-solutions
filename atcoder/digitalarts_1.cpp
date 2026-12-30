#include <cstdio>
#include <vector>
#include <string>
#include <iostream>
using namespace std;
int main(){string line;if(!getline(cin,line))return 0;int n;if(scanf("%d",&n)!=1)return 0;
vector<string> pat(n);
for(int i=0;i<n;i++)cin>>pat[i];
vector<string> words;string cur;
for(size_t i=0;i<=line.size();i++){
 if(i==line.size()||line[i]==' '){words.push_back(cur);cur="";}else cur+=line[i];}
string out;
for(size_t w=0;w<words.size();w++){
 if(w)out+=" ";
 string s=words[w];bool hit=false;
 for(int p=0;p<n&&!hit;p++){
  if(pat[p].size()!=s.size())continue;
  bool ok=true;
  for(size_t i=0;i<s.size();i++){char c=pat[p][i];if(c=='*')continue;if(c!=s[i]){ok=false;break;}}
  if(ok)hit=true;}
 if(hit)out+=string(s.size(),'*');else out+=s;}
printf("%s\n",out.c_str());
return 0;}
