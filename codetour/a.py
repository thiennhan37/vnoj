from math import *

# nhập 3 số

s = input()
n = len(s)
s = " " + s
dp = [[0] * (n + 5) for _ in range(n + 5)]

dp[0][0] = 1
for i in range(1, n + 1): 
    for j in range(0, i + 1):
        if((s[i] == '(' or s[i] == '?') and j > 0): dp[i][j] += dp[i - 1][j - 1]
        if((s[i] == ')' or s[i] == '?') and j + 1 <= i - 1): dp[i][j] += dp[i - 1][j + 1]

print(dp[n][0])
# for i in range(1, n + 1):
    # print(i, dp[i], sep = ' ', end = '\n')
# print(dp[n])