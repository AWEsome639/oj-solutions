#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;scanf("%d",&n);unsigned long long p=1;
for(int i=0;i<n;i++){unsigned long long a;scanf("%llu",&a);p*=a;}
printf("%llu\n",p);return 0;}
