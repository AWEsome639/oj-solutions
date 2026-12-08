// LOJ #10240 「一本通 6.6 练习 11」树屋阶梯
// 原题：AHOI 2012 树屋阶梯
//
// 题意：用 N 个空心钢材搭一个高度 N 的 1 尺台阶阶梯，每级台阶高 1 宽 1，
//       钢材截面各边长为 1 尺的整数倍、尺寸任选且数量充足，求搭建方案数。
//
// 结论：方案数即第 N 个卡特兰数 Catalan(N) = C(2N, N) / (N + 1)。
//       数据范围 1 <= N <= 500，答案无模数，需高精度。
//
// 做法：Catalan(0) = 1，
//       Catalan(k) = Catalan(k-1) * (4k - 2) / (k + 1)，
//       每步只对一个 32 位整数做乘/除，用 10^9 进制高精度实现。

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>

namespace {

const uint32_t kBase = 1000000000u;  // 10^9
const int kBaseDigits = 9;

// 非负大整数：小端序、10^9 进制，仅支持「乘一个 uint32」与「除一个 uint32」。
class BigUInt {
 public:
  BigUInt() { digits_.push_back(1); }  // 初值为 1（Catalan(0)）

  void Mul(uint32_t factor) {
    uint64_t carry = 0;
    for (size_t i = 0; i < digits_.size(); ++i) {
      uint64_t cur = static_cast<uint64_t>(digits_[i]) * factor + carry;
      digits_[i] = static_cast<uint32_t>(cur % kBase);
      carry = cur / kBase;
    }
    while (carry > 0) {
      digits_.push_back(static_cast<uint32_t>(carry % kBase));
      carry /= kBase;
    }
    Trim();
  }

  // 返回余数；调用方需保证除尽（卡特兰递推每一步都能整除）。
  uint32_t Div(uint32_t divisor) {
    uint64_t rem = 0;
    for (size_t i = digits_.size(); i-- > 0;) {
      uint64_t cur = rem * kBase + digits_[i];
      digits_[i] = static_cast<uint32_t>(cur / divisor);
      rem = cur % divisor;
    }
    Trim();
    return static_cast<uint32_t>(rem);
  }

  void Print() const {
    std::printf("%u", static_cast<unsigned>(digits_.back()));
    for (size_t i = digits_.size() - 1; i-- > 0;) {
      std::printf("%0*u", kBaseDigits, static_cast<unsigned>(digits_[i]));
    }
    std::printf("\n");
  }

 private:
  void Trim() {
    while (digits_.size() > 1 && digits_.back() == 0) digits_.pop_back();
  }

  std::vector<uint32_t> digits_;
};

}  // namespace

int main() {
  int n = 0;
  if (std::scanf("%d", &n) != 1) return 0;
  if (n < 0) n = 0;  // 题面保证 N >= 1；负数视作空阶梯，输出 1，不做截断

  BigUInt cat;  // Catalan(0) = 1
  for (int k = 1; k <= n; ++k) {
    cat.Mul(static_cast<uint32_t>(4 * k - 2));
    uint32_t rem = cat.Div(static_cast<uint32_t>(k + 1));
    assert(rem == 0);  // 数学上必然整除；不整除说明递推写错了
    (void)rem;
  }
  cat.Print();
  return 0;
}
