#include <bits/stdc++.h>
using namespace std;
int main(){int n,q;scanf("%d %d",&n,&q);
 vector<int>rate(n),kg(n);
 vector<multiset<int>>st(200005);
 multiset<int>glob;
 for(int i=0;i<n;i++){scanf("%d %d",&rate[i],&kg[i]);kg[i]--;}
 for(int i=0;i<n;i++)st[kg[i]].insert(rate[i]);
 for(int i=0;i<200005;i++)if(!st[i].empty())glob.insert(*st[i].rbegin());
 while(q--){int c,d;scanf("%d %d",&c,&d);c--;d--;
  int old=kg[c];
  auto it=st[old].find(rate[c]);
  if(!st[old].empty()){auto m=glob.find(*st[old].rbegin());if(m!=glob.end())glob.erase(m);}
  st[old].erase(it);
  if(!st[old].empty())glob.insert(*st[old].rbegin());
  auto it2=st[d].begin();
  (void)it2;
  if(!st[d].empty()){auto m=glob.find(*st[d].rbegin());if(m!=glob.end())glob.erase(m);}
  st[d].insert(rate[c]);kg[c]=d;
  glob.insert(*st[d].rbegin());
  printf("%d\n",*glob.begin());}
 return 0;}
