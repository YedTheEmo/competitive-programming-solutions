#include <cstdio>
#include <unordered_map>

int main() {
  // Hash Map of best runs
  std::unordered_map<char, int> BaseMap;
  char Character = std::getchar();
  char PreviousCharcter = Character;
  int CurrentRunLength = 0;
  while (Character != '\n') {
    if (Character == PreviousCharcter)
      ++CurrentRunLength;
    else { // Handle Previous Character Run Length and Reset CurrentRunLength to
      int PreviousRunLength = BaseMap[PreviousCharcter];
      BaseMap[PreviousCharcter] = std::max(PreviousRunLength, CurrentRunLength);
      CurrentRunLength = 1; // Set New Character's run length to 1
      PreviousCharcter = Character;
    }
    Character = std::getchar();
  }
  BaseMap[PreviousCharcter] = CurrentRunLength;
  printf("%d", std::max(std::max(BaseMap['A'], BaseMap['C']),
                        std::max(BaseMap['T'], BaseMap['G'])));
  return 0;
}
