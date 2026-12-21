#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;vector<int> p;for(int i=0;i<(int)s.size();i++)if(s[i]=='#')p.push_back(i+1);for(int i=0;i+1<(int)p.size();i+=2)printf("%d,%d\n",p[i],p[i+1]);return 0;}
