#include <cstdio>
#include <string>
#include <iostream>
#include <vector>
int main(){int N;scanf("%d",&N);std::string s;std::cin>>s;int k=0;for(char c:s)if(c=='1')k++;if(k==0){printf("0\n");return 0;}int cur=0,best=0;for(int i=0;i<N;i++){if(s[i]=='1')cur++;if(i>=k&&s[i-k]=='1')cur--;if(i>=k-1&&cur>best)best=cur;}printf("%d\n",k-best);return 0;}
