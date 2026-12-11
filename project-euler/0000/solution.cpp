#include <cstdint>
#include <iostream>

/*
A number is a perfect square, or a square number, if it is the square of a
positive integer. For example, 25 is a square number because 5^2 = 5 x 5 = 25;
it is also an odd square. The first 5 square numbers are: 1, 4, 9, 16, 25, and
the sum of the odd squares is 1 + 9 + 25 = 35 Among the first 551 thousand
square numbers, what is the sum of all the odd squares?
*/
void solve() {
  int64_t N = 551'000;
  int64_t Result = 0;
  for (int I = 1; I <= N;) {
    Result += I * I; // Square the index and accumulate to Result
    I += 2;
  }
  std::cout << Result << '\n';
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cout.tie(nullptr);
  solve();
  return 0;
}
