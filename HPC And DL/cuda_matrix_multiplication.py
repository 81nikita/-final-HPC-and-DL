from numba import cuda
import numpy as np

# CUDA Kernel for Matrix Multiplication
@cuda.jit
def matMul(A, B, C):
    
    row = cuda.threadIdx.x
    col = cuda.threadIdx.y

    if row < C.shape[0] and col < C.shape[1]:

        sum = 0

        for k in range(A.shape[1]):
            sum += A[row][k] * B[k][col]

        C[row][col] = sum


# Input size
n = int(input("Enter size of matrix: "))

print("Enter first matrix:")
A = []

for i in range(n):
    row = list(map(int, input().split()))
    A.append(row)

print("Enter second matrix:")
B = []

for i in range(n):
    row = list(map(int, input().split()))
    B.append(row)

# Convert to numpy arrays
A = np.array(A, dtype=np.int32)
B = np.array(B, dtype=np.int32)

# Result matrix
C = np.zeros((n, n), dtype=np.int32)

# Launch CUDA Kernel
matMul[(1,1), (n,n)](A, B, C)

print("\nResult Matrix:")

for i in range(n):
    for j in range(n):
        print(C[i][j], end=" ")
    print()