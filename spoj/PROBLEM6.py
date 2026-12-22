import sys,math
d=sys.stdin.read().split()
for i in range(1,int(d[0])*2,2):
 a=int(d[i]);b=int(d[i+1]);print(math.factorial(a)//math.factorial(b))
