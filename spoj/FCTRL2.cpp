#include <bits/stdc++.h>
using namespace std;
int main(){int t;scanf("%d",&t);while(t--){int n;scanf("%d",&n);vector<int> d;d.push_back(1);for(int i=2;i<=n;i++){int carry=0;for(size_t j=0;j<d.size();j++){int v=d[j]*i+carry;d[j]=v%10;carry=v/10;}while(carry){d.push_back(carry%10);carry/=10;}}for(int j=(int)d.size()-1;j>=0;j--)printf("%d",d[j]);printf("\n");}return 0;}
