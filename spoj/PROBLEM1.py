import sys
d=sys.stdin.read().split()
t=int(d[0])
for i in range(1,t+1):
 n=int(d[i])
 print("NOT POSSIBLE" if n<1 else " ".join(map(str,range(n-1,-1,-1))))
