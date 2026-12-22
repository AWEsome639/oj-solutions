#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string dummy;getline(cin,dummy);while(T--){int n;if(!(cin>>n))break;cin.ignore(1000000,'\n');string s;getline(cin,s);while(!s.empty()&&(s.back()=='\r'||s.back()=='\n'))s.pop_back();int pad=n-(int)s.size();if(pad<0)pad=0;int left=(pad+1)/2,right=pad/2;cout<<string(left,'*')<<s<<string(right,'*')<<"\n";}return 0;}
