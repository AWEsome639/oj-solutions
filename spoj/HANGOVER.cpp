#include <bits/stdc++.h>
using namespace std;
int main(){double l;while(scanf("%lf",&l)==1 && l>0.0){double s=0;int n=0;while(s<l-1e-12){n++;s+=1.0/(n+1);}printf("%d card(s)\n",n);}return 0;}
