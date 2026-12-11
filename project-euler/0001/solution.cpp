/*
 * Live for Art
                █                          █
        ▓▓▓▓█▒░░ █      ░▒█ ▒▒▒▒█         █ ░░▒█▓▓▓▓
     ▓▓▓▓▓▓▓▓█░░▒██    ░░░░▓░░░░▒░       ██▒░░█▓▓▓▓▓▓▓▓
    ▓▓▓█░▒▓▓▓▓▓▓▓█    ███ ▒    ▒░▒█       █▓▓▓▓▓▓▓▒░█▓▓▓
  ▓▓░▒▓▓▓▓▓▓▓▓▓▓░              █░░█        ░▓▓▓▓▓▓▓▓▓▓▒░▓▓
 ▓░▓▓▓▓▓▓▓▓▓▓▓▓▓█            ░░░▒░         █▓▓▓▓▓▓▓▓▓▓▓▓▓░▓
 ▒▓▓▓▓▓▓▓▓▓█░▒▒▒▒█    ▒░░░░▒█░░░▒▒░░░░░░  █░░▒░░█▓▓▓▓▓▓▓▓▓▒
░▓▓▓▓▓▓▓▓░▓▓▓▓░▓▓▓▓▓█▒▒█▒▒▒░░░░░▒░▒▒█░░█▓▓▓▓▓░▓▓▓▓░▓▓▓▓▓▓▓▓░
▒▓▓▓▓▓▓▓░▓▓▓▓▓▓██▓▓▓▓▓▓█▓▒▓░░░░█▒██░█▓▓▓▓▓▓██▓█▓▓▓▓░▓▓▓▓▓▓▓▓
█▓▓▓▓▓▓▓▓            ▓▓█░█▒░░░░▒░▒█░█▓▓            ▓▓▓▓▓▓▓▓█
▒▓▓                      ▓▒░░░▒▒░▒▓                      ▓▓▒
░▓                         ░█░░▒▒▒                        ▓░
 ▓                  ▒░░▓▒ ▓▒░░░▒▒▒░ ▒▒█ ░                 ▓
 █                 ░  ░ ▒▒▒ ░░░▒▒▒█▒▒ ░▒                  █
                             ░█▒░
                             ▓██▒▒▒▒▒▒▒▒▒▒░░
                             ░█░▒░█       ▒▒░▒
                         █░▒▒▒ █░█░▒      █▒▒▒
                 ▒░░░░░░▒        ░▒▒░▒▒▒▒▒▒▒▒
                                    ░▒▒▒░░░

*/

/*
If we list all the natural numbers below 10 that are multiples of 3 or 5, we get
3, 5, 6 and 9. The sum of these multiples is 23. Find the sum of all the
multiples of 3 or 5 below 1000.
*/

#include <iostream>

static void solve() {
  int N = 1000;
  int64_t Result = 0;
  for (int I = 0; I < N; ++I) {
    if (I % 3 == 0 || I % 5 == 0)
      Result += I;
  }
  std::cout << Result << '\n';
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  solve();
  return 0;
}
