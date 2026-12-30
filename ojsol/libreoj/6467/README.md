# LOJ #6467 'Zip' Quine（提交答案题）

提交 #2648664，Accepted 100 分，1 个测试点通过。

题目要求用 `print` / `repeat` 两个命令写出一个输出自身源代码的 Quine：

- `print count`：把其后 `count` 行源文件复制到输出；
- `repeat count index`：从当前输出倒数第 `index` 行起，复制 `count` 行到输出（repeat 可复制自己产生的输出）。

`zipquine.txt` 为 11 行固定点程序，本地按题目给出的 C++ 语义逐行模拟，最终输出与源文件逐行一致，校验器输出 100。命令序列：

```
print 1
print 1
print 1
print 1
print 1
print 1
repeat 3 2
print 2
repeat 3 2
print 2
repeat 3 2
```

校验器 `zipquine.cpp` 来自题目公开测试数据；本地模拟脚本与校验器口径一致。
