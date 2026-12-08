#include <cstdio>
#include <vector>
int main(){int n;if(scanf("%d",&n)!=1)return 0;
std::vector<int> d;d.push_back(1);
for(int i=0;i<=n;i++){int carry=0;for(size_t j=0;j<d.size();j++){int cur=d[j]*2+carry;d[j]=cur%10;carry=cur/10;}if(carry)d.push_back(carry);}
int borrow=2;for(size_t j=0;j<d.size()&&borrow;j++){int cur=d[j]-borrow;if(cur<0){d[j]=cur+10;borrow=1;}else{d[j]=cur;borrow=0;}}
for(int j=(int)d.size()-1;j>=0;j--)printf("%d",d[j]);printf("\n");return 0;}
