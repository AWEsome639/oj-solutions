#include <cstdio>
#include <deque>
#include <string>
int main(){int q;scanf("%d",&q);std::deque<std::string> dq;char s[32];for(int i=0;i<q;i++){int t;scanf("%d",&t);if(t==1){scanf("%s",s);dq.push_back(std::string(s));}else if(t==2){printf("%s\n",dq.front().c_str());}else{dq.pop_front();}}return 0;}
