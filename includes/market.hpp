#ifndef MARKET_HPP
#define MARKET_HPP

#include <stdexcept>
#include <string>

#include "stall.hpp"

class Market {
public:
  Market() = default;

  void AddStall(Stall& stall);

  void RemoveStall(std::string stall_name);

  double FindCheapest(std::string item_name);

  void Free();

  void CopyData(const Market& other);
  // special member functions we might not have covered yet.
  Market(const Market& rhs) { CopyData(rhs); }
  Market& operator=(const Market& rhs) {
    CopyData(rhs);
    return *this;
  }
  ~Market() { Free(); }

private:
  Stall* stalls_ = nullptr;
  unsigned int size_ = 0;
};

#endif  // MARKET_HPP