#include <cstdio>
#include <cstring>
#include <deque>
#include <vector>
int main(){char s[500005];scanf("%s",s);int n=strlen(s);std::deque<char> dq;int rev=0;for(int i=0;i<n;i++){if(s[i]=='R'){rev^=1;}else{if(!rev){dq.push_back(s[i]);while(dq.size()>=2){int a=dq[dq.size()-1],b=dq[dq.size()-2];if(a==b){dq.pop_back();dq.pop_back();}else break;}}else{dq.push_front(s[i]);while(dq.size()>=2){int a=dq[0],b=dq[1];if(a==b){dq.pop_front();dq.pop_front();}else break;}}}}std::vector<char> v(dq.begin(),dq.end());if(rev){for(size_t i=0;i<v.size()/2;i++){char t=v[i];v[i]=v[v.size()-1-i];v[v.size()-1-i]=t;}}std::vector<char> out;for(size_t i=0;i<v.size();i++){if(!out.empty()&&out.back()==v[i])out.pop_back();else out.push_back(v[i]);}out.push_back(0);printf("%s\n",&out[0]);return 0;}
