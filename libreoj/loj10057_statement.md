# LOJ #10057 「一本通 2.4 例 1」Keywords Search

原题来自 HDU 2222。

## 题目描述
给定 n 个长度不超过 50 的由小写英文字母组成的单词准备查询，以及一篇长为 m 的文章，
问：文中出现了多少个待查询的单词。多组数据。

## 输入格式
第一行一个整数 T，表示数据组数；
对于每组数据，第一行一个整数 n，接下去 n 行表示 n 个单词，最后一行输入一个字符串，表示文章。

## 输出格式
对于每组数据，输出一个数，表示文中出现了多少个待查询的单词。

## 样例（逐字）
```
1
5
she
he
say
shr
her
yasherhs
```
输出：
```
3
```

## 数据范围
1 <= n <= 10^4, 1 <= m <= 10^6

## 判题
timeLimit 1000 ms / memoryLimit 512 MB / checker = lines (caseSensitive) / subtasks = null

## 算法
Aho-Corasick 自动机：
- 数组 trie，节点数 = sum|pat| <= 5e5
- BFS 建 fail 指针，同时把缺失转移补成自动机（ch[u][c] = ch[fail[u]][c]）
- 扫描文章时沿 fail 链回溯，用 vis[] 打戳保证每个模式节点只计一次
- 复杂度 O(sum|pat|*26 + |text|)，空间 O(5e5)

## 验证
- 官方样例逐字：输出 3 ✅
- 自造：`1 / a / aaa` → 1（一个模式节点）✅
- 自造：`2 / ab / ab / abab` → 2（重复模式分别计数，HDU 2222 标准口径）✅
- 纯 ASCII：wc -c == wc -m == 3181 ✅
