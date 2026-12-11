#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <numeric>
#include <vector>

static inline int getInteger() {
  int Result = 0;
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
  int Input = getInteger();
  // Validity Check
  int SummationInput = (Input * (Input + 1)) / 2;
  // Only pass if summation is divisible by two
  if (SummationInput % 2 != 0) {
    printf("NO\n");
    return 0;
  }
  printf("YES\n");
  // Initialize Sets
  std::vector<int> FullSet;
  FullSet.resize(Input);
  std::ranges::iota(FullSet, 1);

  std::vector<int> SetA;
  SetA.reserve(std::ceil(static_cast<float>(Input) / 2));
  std::vector<int> SetB;
  SetB.reserve(std::ceil(static_cast<float>(Input) / 2));
  int L = 1;
  int R = (Input % 2 == 0) ? Input : Input - 1;

  // Inward Fill Set A
  while (L < R) {
    SetA.emplace_back(L);
    SetA.emplace_back(R);
    L += 2;
    R -= 2;
  }

  // Sort Set A
  std::sort(SetA.begin(), SetA.end());

  // Fill Set B
  std::set_difference(FullSet.begin(), FullSet.end(), SetA.begin(), SetA.end(),
                      std::back_inserter(SetB));

  printf("%lu\n", SetA.size());
  for (std::size_t I = 0; I < SetA.size() - 1; ++I)
    printf("%d ", SetA[I]);
  printf("%d\n", SetA[SetA.size() - 1]);

  printf("%lu\n", SetB.size());
  for (std::size_t I = 0; I < SetB.size() - 1; ++I)
    printf("%d ", SetB[I]);
  printf("%d\n", SetB[SetB.size() - 1]);

  return 0;
}
