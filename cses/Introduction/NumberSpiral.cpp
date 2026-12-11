#include <cstdint>
#include <cstdio>
#include <vector>

static inline int64_t getInteger() {
  int64_t Result = 0;
  char Character = getchar();
  // Handle whitespace
  while (Character < '0' || Character > '9')
    Character = std::getchar();
  // Handle digits
  while (Character >= '0' && Character <= '9') {
    Result = Result * 10 + (Character - '0');
    Character = std::getchar();
  }
  return Result;
}

static inline int64_t solve() {
  int64_t Row = getInteger();
  int64_t Column = getInteger();
  std::pair<int64_t, int64_t> RowStartDirection =
      (Row % 2 == 0) ? std::pair{Row * Row, -1}
                     : std::pair{Row * Row - ((2 * Row) - 2), 1};

  std::pair<int64_t, int64_t> ColumnStartDirection =
      (Column % 2 == 0) ? std::pair{Column * Column - ((2 * Column) - 2), 1}
                        : std::pair{Column * Column, -1};
  return std::max(
      RowStartDirection.first + (RowStartDirection.second * (Column - 1)),
      ColumnStartDirection.first + (ColumnStartDirection.second * (Row - 1)));
}

int main() {
  int64_t TestCaseCount = getInteger();
  std::vector<int64_t> Answers;
  Answers.reserve(TestCaseCount);
  while (TestCaseCount) {
    Answers.emplace_back(solve());
    --TestCaseCount;
  }
  for (const int64_t Answer : Answers)
    printf("%ld\n", Answer);
  return 0;
}
