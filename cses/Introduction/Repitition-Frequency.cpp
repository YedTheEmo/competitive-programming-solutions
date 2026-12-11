#include <cstdio>
#include <unordered_map>

int main() {
  std::unordered_map<char, int> BaseMap;
  char Character = std::getchar();
  while (Character != '\n') {
    ++BaseMap[Character];
    Character = std::getchar();
  }
  printf("%d", std::max(std::max(BaseMap['A'], BaseMap['C']),
                        std::max(BaseMap['T'], BaseMap['G'])));
  return 0;
}
