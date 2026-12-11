#include <cstdint>
#include <cstdio>

static inline int64_t readInteger() {
  int64_t Result = 0;
  int64_t Sign = 1;
  char Character = std::getchar();
  // Skip whitespace and handle sign
  while (Character < '0' || Character > '9') {
    if (Character == '-')
      Sign = -1;
    Character = std::getchar();
  }
  // Read Integer
  while (Character >= '0' && Character <= '9') {
    Result = Result * 10 + (Character - '0');
    Character = std::getchar();
  }
  return Result * Sign;
}

int main() {
  int64_t Input = readInteger();
  while (Input != 1) {
    printf("%ld ", Input);
    if (Input % 2 == 0)
      Input /= 2;
    else
      Input = (Input * 3) + 1;
  }
  printf("%ld", Input);
  return 0;
}
