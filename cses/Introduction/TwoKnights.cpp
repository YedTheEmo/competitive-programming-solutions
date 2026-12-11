#include <cstdint>
#include <cstdio>
#include <ranges>
#include <vector>

static inline int64_t factorial(int64_t N) {
  int64_t Result = 1;
  for (int I = 1; I <= N; ++I)
    Result *= I;
  return Result;
}

static inline int64_t choose(int64_t N, int64_t R) {
  if (R > N)
    return 0;
  if (R > N - R)
    R = N - R;
  int64_t Result = 1;
  for (int64_t I = 1; I <= R; ++I)
    Result = Result * (N - R + I) / I;
  return Result;
}

static inline int64_t getInteger() {
  int64_t Result = 0;
  char Character = std::getchar();
  while (Character < '0' || Character > '9')
    Character = std::getchar();
  while (Character >= '0' && Character <= '9') {
    Result = Result * 10 + (Character - '0');
    Character = std::getchar();
  }
  return Result;
}

int main() {
  int64_t Input = getInteger();
  if (Input == 1L) {
    printf("0\n");
    return 0;
  }

  // std::vector<int64_t> TriangularSet =
  //     std::views::iota(int64_t(0), Input - 1) |
  //     std::views::transform([](int64_t N) { return N * (N + 1) / 2; }) |
  //     std::ranges::to<std::vector<int64_t>>();
  std::vector<int64_t> TriangularSet;
  for (int64_t N = 0; N < Input - 1; ++N)
    TriangularSet.push_back(N * (N + 1) / 2);

  for (int64_t I = 1; I <= Input; ++I)
    printf("%ld\n", std::max(0L, choose(I * I, 2) -
                                     8 * TriangularSet[std::max(0L, I - 2L)]));
  return 0;
}
