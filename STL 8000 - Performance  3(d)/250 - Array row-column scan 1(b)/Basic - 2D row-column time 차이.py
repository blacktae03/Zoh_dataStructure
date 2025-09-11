
import math
import time
import numpy as np

N= 1000
My    = np.zeros(( N, N))


start = time.time()
for i in range(N) :
    for j in range(N):
        My[i][j]= i+j
end = time.time()

print(f"columnwise looping {end - start:.5f} sec")

start = time.time()
for i in range(N) :
    for j in range(N):
        My[j][i]= i+j
end = time.time()

print(f"rowwise looping {end - start:.5f} sec")