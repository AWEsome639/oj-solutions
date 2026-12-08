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
int main(){static char A[5005];long long b;scanf("%s",A);scanf("%lld",&b);
 int n=strlen(A);string q;long long rem=0;bool started=false;
 for(int i=0;i<n;i++){rem=rem*10+(A[i]-'0');
  long long d=rem/b;rem%=b;
  if(d>0||started){q+=(char)('0'+d);started=true;}}
 if(q.empty())q="0";
 printf("%s\n",q.c_str());}
