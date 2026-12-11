#include <cstdint>
#include <cstdio>
#include <set>
#include <vector>

static inline int64_t readInteger() {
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
  // Get Number Of Tickets and Number of Customers
  int64_t NumberOfTickets = readInteger();
  int64_t NumberOfCustomers = readInteger();

  // Fill Ticket Price Catalogue
  std::multiset<int64_t> TicketPrices;
  for (std::size_t I = 0; I < NumberOfTickets; ++I) {
    TicketPrices.insert(readInteger());
  }

  // Fill Max Price Query Quee per Customer
  std::vector<int64_t> CustomerMaxPrices;
  CustomerMaxPrices.reserve(NumberOfCustomers);
  for (std::size_t I = 0; I < NumberOfCustomers; ++I) {
    CustomerMaxPrices.emplace_back(readInteger());
  }

  // Logic for Ticket Price Orders and Ticket Delete
  for (std::size_t I = 0; I < NumberOfCustomers; ++I) {
    auto UpperBoundItr = TicketPrices.upper_bound(CustomerMaxPrices[I]);
    if (UpperBoundItr != TicketPrices.begin()) {
      --UpperBoundItr;
      printf("%ld\n", *UpperBoundItr);
      TicketPrices.erase(UpperBoundItr);
    } else {
      printf("-1\n");
    }
  }
  return 0;
}
