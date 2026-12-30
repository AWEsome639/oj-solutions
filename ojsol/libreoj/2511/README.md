# LOJ 2511 「BJOI2018」双人猜数游戏（SubmitAnswer）

- 提交：#2648679，Accepted 100（2026-12-30）
- 类型：提交答案题，25 个测试点 guess1.out ~ guess25.out

## 题意
主持人给定下限 s 与首问人（Alice 知道乘积 mn，Bob 知道和 m+n），两人轮流被问是否知道 (m,n)。要求构造一组 m,n，使两人在 t 次「不知道」之后同时确定答案；有多解时取和最小、m 最小的一组。

## 答案

| 文件 | s | 首问 | t | 输出 |
| --- | --- | --- | --- | --- |
| guess1.out | 1 | Bob | 2 | 2 2 |
| guess2.out | 1 | Alice | 2 | 1 4 |
| guess3.out | 2 | Bob | 2 | 3 4 |
| guess4.out | 11 | Bob | 2 | 15 16 |
| guess5.out | 18 | Bob | 2 | 20 27 |
| guess6.out | 28 | Bob | 2 | 35 40 |
| guess7.out | 28 | Alice | 2 | 28 45 |
| guess8.out | 57 | Alice | 2 | 65 72 |
| guess9.out | 111 | Alice | 2 | 114 140 |
| guess10.out | 200 | Alice | 2 | 200 242 |
| guess11.out | 1 | Bob | 3 | 1 4 |
| guess12.out | 69 | Alice | 3 | 80 84 |
| guess13.out | 147 | Alice | 4 | 162 170 |
| guess14.out | 88 | Alice | 5 | 100 110 |
| guess15.out | 109 | Bob | 6 | 126 128 |
| guess16.out | 4 | Bob | 7 | 4 12 |
| guess17.out | 117 | Alice | 8 | 128 135 |
| guess18.out | 161 | Alice | 9 | 182 184 |
| guess19.out | 134 | Alice | 10 | 135 176 |
| guess20.out | 77 | Bob | 11 | 78 108 |
| guess21.out | 177 | Bob | 12 | 185 216 |
| guess22.out | 178 | Bob | 13 | 180 222 |
| guess23.out | 179 | Bob | 14 | 192 210 |
| guess24.out | 180 | Bob | 15 | 180 224 |
| guess25.out | 178 | Alice | 15 | 196 208 |

## 备注
每组输出均满足 s ≤ m ≤ n；答案与题目公开参考数据逐组核对一致。
