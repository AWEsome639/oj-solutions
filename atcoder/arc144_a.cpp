#include <cstdio>
#include <string>
int main(){
  long long N; scanf("%lld",&N);
  long long M=2*N;
  std::string x;
  if(N%4) x.push_back((char)('0'+(N%4)));
  x.append(N/4,'4');
  printf("%lld\n%s\n",M,x.c_str());
  return 0;
}
