#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
char s[200005];vector<int> pos[26];
int main(){int n;scanf("%d",&n);scanf("%s",s);
 for(int i=0;i<n;i++)pos[s[i]-'a'].push_back(i);
 int l=0,r=n-1;
 while(l<r){
  int best=-1,bb=-1;
  for(int c=0;c<26;c++){
    vector<int>::iterator it=lower_bound(pos[c].begin(),pos[c].end(),l+1);
    if(it==pos[c].end())continue;if(*it>r)continue;
    vector<int>::iterator it2=upper_bound(pos[c].begin(),pos[c].end(),r);--it2;
    best=c;bb=*it2;break;
  }
  if(best<0)break;
  if(best<s[l]-'a'){
    int i=l,j=bb;
    vector<int>&a=pos[s[i]-'a'];vector<int>&b=pos[s[j]-'a'];
    swap(s[i],s[j]);
    for(size_t k=0;k<a.size();k++)if(a[k]==i){a.erase(a.begin()+k);break;}
    for(size_t k=0;k<b.size();k++)if(b[k]==j){b.erase(b.begin()+k);break;}
    a.insert(lower_bound(a.begin(),a.end(),j),j);
    b.insert(lower_bound(b.begin(),b.end(),i),i);
    l++;r=j-1;
  }else l++;
 }
 printf("%s\n",s);return 0;}
