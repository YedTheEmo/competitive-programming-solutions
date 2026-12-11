#include <cstdint>
#include <cstdio>

static inline int64_t readInteger() {
  int64_t Result = 0;
  int Sign = 1;
  char Character = std::getchar();
  // Skip whitespace, handle sign
  while (Character < '0' || Character > '9') {
    if (Character == '-')
      Sign = -1;
    Character = std::getchar();
  }
  // Accumulate digits
  while (Character >= '0' && Character <= '9') {
    Result = Result * 10 + (Character - '0');
    Character = std::getchar();
  }
  return Result * Sign;
}

int main() {
  int64_t MaxNumber = readInteger();
  // n(n+1)/2
  int64_t MaxSum = (MaxNumber * (MaxNumber + 1)) / 2;

  // Partial Sum
  int64_t PartialSum = 0;
  for (int I = 0; I < MaxNumber - 1; ++I) {
    PartialSum += readInteger();
  }
  printf("%ld", MaxSum - PartialSum);
  return 0;
}
