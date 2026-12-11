#include <cstdint>
#include <cstdio>
#include <vector>

static inline int getInteger() {
  int Result = 0;
  char Character = getchar();
  // Handle whitespaces
  while (Character < '0' || Character > '9')
    Character = std::getchar();
  while (Character >= '0' && Character <= '9') {
    Result = (Result * 10) + (Character - '0');
    Character = std::getchar();
  }
  return Result;
}

int main() {
  int64_t Counter = 0;
  int N = getInteger();
  std::vector<int> Vector;
  Vector.reserve(N);
  Vector.emplace_back(getInteger()); // Pre emplace to avoid below zero-indexing
  for (int I = 1; I < N; ++I) {      // Start at 1
    Vector.emplace_back(getInteger());
    // If current element is smaller than previous element
    // Set current to previous and set counter to add the difference
    if (Vector[I] < Vector[I - 1]) {
      Counter += Vector[I - 1] - Vector[I];
      Vector[I] = Vector[I - 1];
    }
  }
  printf("%ld", Counter);
  return 0;
}
