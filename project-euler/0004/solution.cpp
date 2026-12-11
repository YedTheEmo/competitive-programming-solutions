#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using int128 = __int128_t;

int64_t gcd(int64_t a, int64_t b) {
  while (b) {
    a %= b;
    std::swap(a, b);
  }
  return std::abs(a);
}

int64_t mod_exp(int64_t base, int64_t exp, int64_t mod) {
  int64_t res = 1;
  base %= mod;
  while (exp > 0) {
    if (exp % 2 == 1)
      res = (int128)res * base % mod;
    base = (int128)base * base % mod;
    exp /= 2;
  }
  return res;
}

int legendre(int64_t n, int64_t p) {
  if (n % p == 0)
    return 0;
  int64_t rem = mod_exp(n, (p - 1) / 2, p);
  return (rem == p - 1) ? -1 : rem;
}

bool is_prime(int64_t n) {
  if (n < 2)
    return false;
  for (int64_t i = 2; i * i <= n; ++i) {
    if (n % i == 0)
      return false;
  }
  return true;
}

std::vector<int64_t> build_factor_base(int64_t N, int64_t B) {
  std::vector<int64_t> fb;
  for (int64_t p = 2; p <= B; ++p) {
    if (is_prime(p)) {
      if (p == 2 || legendre(N, p) == 1) {
        fb.push_back(p);
      }
    }
  }
  return fb;
}

struct Relation {
  int64_t a;
  int64_t Q;
  std::vector<int> exp;
  std::vector<uint8_t> bit;
};

int64_t quadratic_sieve(int64_t N, int64_t smoothness_bound = 150) {
  if (N <= 3)
    return 0;
  if (N % 2 == 0)
    return 2;

  int64_t rootN = std::sqrt(N);
  if (rootN * rootN == N)
    return rootN;
  if (is_prime(N))
    return 0;

  std::vector<int64_t> fb = build_factor_base(N, smoothness_bound);
  if (fb.empty())
    return 0;

  size_t required_relations = fb.size() + 2;
  std::vector<Relation> relations;

  int64_t a = rootN + 1;
  int64_t max_search = 100000; // Cap search space to prevent infinite loops

  while (relations.size() < required_relations && max_search-- > 0) {
    int64_t Q = a * a - N;
    int64_t rem = Q;

    Relation rel;
    rel.a = a;
    rel.Q = Q;
    rel.exp.assign(fb.size(), 0);
    rel.bit.assign(fb.size(), 0);

    for (size_t i = 0; i < fb.size(); ++i) {
      int64_t p = fb[i];
      while (rem % p == 0) {
        rel.exp[i]++;
        rem /= p;
      }
      rel.bit[i] = rel.exp[i] % 2;
    }

    if (rem == 1) {
      relations.push_back(rel);
    }
    a++;
  }

  if (relations.size() < fb.size() + 1) {
    return 0; // Insufficient relations collected
  }

  size_t rows = relations.size();
  size_t cols = fb.size();

  // Augmented matrix: [relations mod 2 | identity combination matrix]
  std::vector<std::vector<uint8_t>> M(rows,
                                      std::vector<uint8_t>(cols + rows, 0));
  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < cols; ++j) {
      M[i][j] = relations[i].bit[j];
    }
    M[i][cols + i] = 1;
  }

  size_t rank = 0;
  for (size_t c = 0; c < cols && rank < rows; ++c) {
    size_t pivot = rank;
    while (pivot < rows && M[pivot][c] == 0)
      pivot++;
    if (pivot == rows)
      continue;

    std::swap(M[rank], M[pivot]);

    for (size_t r = 0; r < rows; ++r) {
      if (r != rank && M[r][c] == 1) {
        for (size_t j = c; j < cols + rows; ++j) {
          M[r][j] ^= M[rank][j];
        }
      }
    }
    rank++;
  }

  for (size_t r = 0; r < rows; ++r) {
    bool zero_row = true;
    for (size_t c = 0; c < cols; ++c) {
      if (M[r][c] != 0) {
        zero_row = false;
        break;
      }
    }

    if (zero_row) {
      int128 x = 1;
      std::vector<int> total_exp(cols, 0);

      for (size_t i = 0; i < rows; ++i) {
        if (M[r][cols + i]) {
          x = (x * relations[i].a) % N;
          for (size_t j = 0; j < cols; ++j) {
            total_exp[j] += relations[i].exp[j];
          }
        }
      }

      int128 y = 1;
      for (size_t j = 0; j < cols; ++j) {
        if (total_exp[j] > 0) {
          y = (y * mod_exp(fb[j], total_exp[j] / 2, N)) % N;
        }
      }

      int64_t diff = std::abs((int64_t)(x - y));
      int64_t factor = gcd(diff, N);

      if (factor > 1 && factor < N) {
        return factor;
      }
    }
  }

  return 0;
}

static inline void solve() {
  // 6-digit palindromes: P = I * 1000 + rev(I) for I in [997 .. 100]
  // 11 is guaranteed to factor all even-length palindromes,
  // making QS effectively reduce N / 11 if desired.
  for (int I = 997; I >= 100; --I) {
    std::string LeftOfPalindrome = std::to_string(I);
    std::string RightOfPalindrome = LeftOfPalindrome;
    std::reverse(RightOfPalindrome.begin(), RightOfPalindrome.end());
    int64_t Palindrome = std::stoll(LeftOfPalindrome + RightOfPalindrome);

    std::cout << "[BATCH START]::Palindrome Value: " << Palindrome << '\n';

    int64_t factor = quadratic_sieve(Palindrome, 100);
    if (factor < 1000 && factor > 99) {
      int64_t CoFactor = Palindrome / factor;
      if (CoFactor < 1000 && CoFactor > 99) {
        std::cout << factor << '\n' << CoFactor << '\n';
        break;
      }
    }
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  solve();
  return 0;
}
