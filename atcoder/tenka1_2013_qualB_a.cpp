#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int main(){vector<string> v;string s;while(cin>>s)v.push_back(s);sort(v.begin(),v.end());if(v.size()>=7)cout<<v[6]<<endl;else cout<<""<<endl;}
