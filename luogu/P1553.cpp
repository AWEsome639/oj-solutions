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
static string rev(const string& a){
 string t(a.rbegin(),a.rend());
 size_t p=0;while(p+1<t.size()&&t[p]=='0')p++;
 return t.substr(p);}
static string revFrac(const string& a){ // 小数部分：反转后去掉末尾多余 0
 string t=rev(a);
 while(t.size()>1&&t.back()=='0')t.pop_back();
 return t;}
int main(){string s;cin>>s;
 if(!s.empty()&&s.back()=='%'){printf("%s%%\n",rev(s.substr(0,s.size()-1)).c_str());return 0;}
 size_t dot=s.find('.');if(dot!=string::npos){
  printf("%s.%s\n",rev(s.substr(0,dot)).c_str(),revFrac(s.substr(dot+1)).c_str());return 0;}
 size_t sl=s.find('/');if(sl!=string::npos){
  printf("%s/%s\n",rev(s.substr(0,sl)).c_str(),rev(s.substr(sl+1)).c_str());return 0;}
 printf("%s\n",rev(s).c_str());}
