

import math

radius = 16

print("    ", end="")

c = 0
for p in range(0, 16):
    a = p * math.pi / (2 * 16)
    print(f"{int(math.sin(a) * radius)}, ", end="")
    c += 1
    if c == 8:
        c = 0
        print("\n    ", end="")
