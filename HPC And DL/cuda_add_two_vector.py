from numba import cuda
import numpy as np

# CUDA Kernel
@cuda.jit
def add(a, b, c):
    i = cuda.threadIdx.x

    if i < len(c):
        c[i] = a[i] + b[i]

n = int(input("Enter number of elements: "))

a = np.array(list(map(int, input("Enter first vector: ").split())), dtype=np.int32)
b = np.array(list(map(int, input("Enter second vector: ").split())), dtype=np.int32)

c = np.zeros(n, dtype=np.int32)

# Launch CUDA kernel
add[1, n](a, b, c)

print("\nResult:")
print(c)