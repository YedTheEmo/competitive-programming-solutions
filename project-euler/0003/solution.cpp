/*
The prime factors of 13195 are 5, 7, 13 and 29.
What is the largest prime factor of the number 600851475143?
*/

/*
Prime Factorization Algorithm:
While n is divisible by 2, print 2 and divide n by 2.
After step 1, n must be odd. Now start a loop from i = 3 to the square root of
n. While i divides n, print i, and divide n by i. After i fails to divide n,
increment i by 2 because next prime factor will also be odd since we have
already taken care of all the 2 and continue. If n greater than 2, then n is the
last prime factor.
*/

#include <cmath>
#include <iostream>
#include <vector>

static inline void solve() {
  std::vector<int> FactorVector;

  // grab all 2 factors
  int64_t Number = 600'851'475'143;
  while (Number % 2 == 0) {
    FactorVector.emplace_back(2);
    Number = Number / 2;
  }

  // n must be odd at this point.
  for (int I = 3; std::pow(I, 2) <= Number; I += 2) {
    while (Number % I == 0) {
      FactorVector.emplace_back(I);
      Number = Number / I;
    }
  }
  // n is greater than 2
  FactorVector.emplace_back(Number);
  std::cout << FactorVector.back() << '\n';
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  solve();
  return 0;
}
