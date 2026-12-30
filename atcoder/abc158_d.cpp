#include <cstdio>
#include <deque>
#include <string>
int main(){
  char s[200005]; scanf("%s",s);
  std::string S(s);
  std::deque<char> dq(S.begin(),S.end());
  int q; scanf("%d",&q);
  bool rev=false;
  for(int i=0;i<q;i++){
    int t; scanf("%d",&t);
    if(t==1) rev=!rev;
    else {
      int f; char buf[4]; scanf("%d %s",&f,buf);
      char c=buf[0];
      bool front = (f==1) != rev;
      if(front) dq.push_front(c); else dq.push_back(c);
    }
  }
  std::string out;
  if(!rev) out.assign(dq.begin(),dq.end());
  else out.assign(dq.rbegin(),dq.rend());
  printf("%s\n",out.c_str());
}
