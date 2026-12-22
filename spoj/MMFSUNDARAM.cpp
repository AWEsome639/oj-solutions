#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;int m=(n-1)/2;if(m<0)m=0;vector<char> mark(m+1,0);
 for(long long i=1;i+i+2*i*i<=m;i++)for(long long j=i;i+j+2*i*j<=m;j++)mark[i+j+2*i*j]=1;
 vector<int> pr; if(n>=2)pr.push_back(2); for(int k=1;k<=m;k++)if(!mark[k])pr.push_back(2*k+1);
 for(size_t i=0;i<pr.size();i++){if(i)putchar(' ');printf("%d",pr[i]);}puts("");return 0;}
