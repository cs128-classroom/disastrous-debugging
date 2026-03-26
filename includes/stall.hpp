#ifndef STALL_HPP
#define STALL_HPP

#include <stdexcept>
#include <string>

#include "item.hpp"

class Stall {
public:
  Stall() = default;
  Stall(std::string name);

  void AddItem(Item item);

  void RemoveItem(std::string item_name);

  void Restock(std::string item_name, unsigned int amount);

  void SellItem(std::string item_name, unsigned int amount);

  void ChangePrice(std::string item_name, double price);

  void Free();

  Item GetItem(std::string item_name);

  void CopyData(const Stall& other);

  std::string GetName() const { return name_; }
  // special member functions we might not have covered yet.
  Stall(const Stall& rhs) { CopyData(rhs); }
  Stall& operator=(const Stall& rhs) {
    CopyData(rhs);
    return *this;
  }
  ~Stall() { Free(); }

private:
  std::string name_;
  Item* inventory_ = nullptr;
  unsigned int size_ = 0;
  double revenue_ = 0.0;
};

#endif  // STALL_HPP