#include <bits/stdc++.h>
using namespace std;
int main(){int cnt[3][7]={0};for(int i=0;i<3;i++)for(int j=0;j<6;j++){int a;scanf("%d",&a);cnt[i][a]++;}
 int p[3]={4,5,6};long long tot=0;
 sort(p,p+3);do{tot+=(long long)cnt[0][p[0]]*cnt[1][p[1]]*cnt[2][p[2]];}while(next_permutation(p,p+3));
 printf("%.10f\n",tot/216.0);return 0;}
