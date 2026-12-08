<!-- LOJ-2683 「BalticOI 2013」非回文数 Palindrome-Free Numbers
     来源: POST https://api.loj.ac/api/problem/getProblem {id:2683, samples:true}
     抓取: 2026-12-05 22:09 CST（匿名，无需登录）
     限制: 1000 ms / 128 MiB；checker=lines；subtasks=null；2 组官方样例
     实时统计: acceptedSubmissionCount=127 / submissionCount=265（queryProblemSet, 2026-12-05 22:09） -->

# LOJ-2683 「BalticOI 2013」非回文数 Palindrome-Free Numbers

type=Traditional  isPublic=True  subs=?
timeLimit=1000 ms  memoryLimit=128 MiB  checker={'type': 'lines', 'caseSensitive': True}  submittable=True
tags: 2013, BalticOI

## 

一个数是**非回文数**当且仅当不包含长度大于 $1$ 的回文数。比如 $16276$ 是无回文数，而 $17276$ 因为含有 $727$ 而不是。

求区间内有多少个**非回文数**。

## 

一行两个整数 $L, R$（$0 \le L \le R \le 10^{18}$）。

## 

非回文数数量。

## 



## 



## 

对于 $25\%$ 的测试数据，$b − a \le 100 000$.

对于所有测试数据，$0 \le L \le R \le 10^{18}$.

翻译来自 abcdabcd987。

## 官方样例（共 2 组）

### 样例 1 输入
```
123 321
```

### 样例 1 输出
```
153
```

### 样例 2 输入
```
123456789 987654321
```

### 样例 2 输出
```
167386971
```
