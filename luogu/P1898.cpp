#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <algorithm>
using namespace std;
int main(){string s;long long ST;cin>>s>>ST;
 string d;
 for(size_t i=0;i<s.size();i++)d+=to_string(ST+(s[i]-'A'));
 while(true){
  if(d.size()==3&&d=="100")break;
  if(d.size()<=2)break;
  string nd;
  for(size_t i=0;i+1<d.size();i++)nd+=(char)('0'+((d[i]-'0')+(d[i+1]-'0'))%10);
  d=nd;}
 printf("%d\n",atoi(d.c_str()));}
