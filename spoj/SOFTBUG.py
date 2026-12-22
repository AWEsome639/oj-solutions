import sys
data = sys.stdin.buffer.read()
st = bytearray()
for c in data:
    st.append(c)
    if len(st) >= 3 and st[-3] == 66 and st[-2] == 85 and st[-1] == 71:
        del st[-3:]
sys.stdout.buffer.write(bytes(st))
