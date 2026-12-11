#include <cstdio>

static inline int getInteger() {
  int Result = 0;
  char Character = std::getchar();
  while (Character < '0' || Character > '9')
    Character = std::getchar();
  while (Character >= '0' && Character <= '9') {
    Result = (Result * 10) + (Character - '0');
    Character = std::getchar();
  }
  return Result;
}

int main() {
  int N = getInteger();
  if (N <= 4) {
    if (N == 1)
      printf("1\n");
    else if (N == 4)
      printf("2 4 1 3");
    else
      printf("NO SOLUTION");
    return 0;
  }
  for (int I = 1; I <= N; I += 2)
    printf("%d ", I);
  for (int J = 2; J <= N; J += 2) {
    printf("%d ", J);
  }
  return 0;
}
