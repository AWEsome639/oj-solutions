#include <cstdio>
#include <deque>
using namespace std;
int a[200005];
int main(){int n;scanf("%d",&n);for(int i=0;i<n;i++)scanf("%d",&a[i]);
 deque<int> d;for(int i=0;i<n;i++)d.push_back(a[i]);int p=0;bool ok=true;
 while(!d.empty()){
  if((d.back()^p)==0){d.pop_back();continue;}
  if((d.front()^p)!=0){ok=false;break;}
  d.pop_front();p^=1;
 }
 puts(ok?"Yes":"No");return 0;}
