#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;vector<pair<string,string>>a,b;
 for(int i=0;i<N;i++){string s,r;cin>>s>>r;
  if(r=="teacher"||r=="doctor")a.push_back({s,"sensei"});else b.push_back({s,"san"});}
 for(auto&x:a)cout<<x.first<<" "<<x.second<<"\n";
 for(auto&x:b)cout<<x.first<<" "<<x.second<<"\n";
 return 0;}
