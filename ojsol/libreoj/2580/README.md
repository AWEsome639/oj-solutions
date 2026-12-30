# LOJ 2580 「SHOI2011」编译优化（SubmitAnswer）

- 提交：#2648676，Accepted 100（2026-12-30）
- 类型：提交答案题，10 个测试点 compiler1.out ~ compiler10.out

## 题意
SH 语言解释器：26 个寄存器 A..Z；命令 `ADD R1 R2`、`IF R < I1 GOTO LINE I2`、`PRINT R`。对 10 个输入分别求 PRINT 打印的整数。

## 解法
循环体命令对寄存器的作用是线性变换。按命令顺序构造行序矩阵 M（每条 `ADD a+=b` 执行 `row_a += row_b`，保留同体内部顺序更新），再二分循环次数 k 使条件寄存器达到阈值 T，取输出寄存器值；`__int128` 防溢出，C++14 -O2。

## 答案

| 测试点 | 输出 |
| --- | --- |
| compiler1.out | 100 |
| compiler2.out | 1000000000 |
| compiler3.out | 1000000000000000925 |
| compiler4.out | 428911 |
| compiler5.out | 23323 |
| compiler6.out | 288452 |
| compiler7.out | 1000000531162 |
| compiler8.out | 89442725 |
| compiler9.out | 1000000000000000000 |
| compiler10.out | 2828427128 |

## 求解器
`simf.cpp`：行序矩阵 + 二分求最小 k；不同数据按增长量级调整上界（线性 / 平方 / 对数增长）。
