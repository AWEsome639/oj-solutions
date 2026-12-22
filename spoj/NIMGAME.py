fib = [1, 2]
while fib[-1] <= 2000:
    fib.append(fib[-1] + fib[-2])
out = [str(x) for x in fib if 2 <= x <= 2000]
print("\n".join(out))
