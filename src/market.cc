#include "market.hpp"

void Market::AddStall(Stall& stall) {
  for (unsigned int i = 0; i < size_; ++i) {
    if (stalls_[i].GetName() == stall.GetName()) {
      throw std::invalid_argument("stall already exists");
    }
  }

  Stall* new_stalls = new Stall[size_ + 1];
  for (unsigned int i = 0; i < size_; ++i) {
    new_stalls[i] = stalls_[i];
  }

  new_stalls[size_].CopyData(stall);

  delete[] stalls_;
  stalls_ = new_stalls;
  ++size_;
}

void Market::RemoveStall(std::string stall_name) {
  int remove_index = -1;
  for (unsigned int i = 0; i < size_; ++i) {
    if (stalls_[i].GetName() == stall_name) {
      remove_index = static_cast<int>(i);
      break;
    }
  }

  if (remove_index == -1) {
    throw std::invalid_argument("dne");
  }

  if (size_ == 1) {
    delete[] stalls_;
    stalls_ = nullptr;
    size_ = 0;
    return;
  }

  Stall* new_stalls = new Stall[size_ - 1];
  unsigned int new_index = 0;
  for (unsigned int i = 0; i < size_; ++i) {
    if (static_cast<int>(i) != remove_index) {
      new_stalls[new_index] = stalls_[i];
      ++new_index;
    }
  }

  delete[] stalls_;
  stalls_ = new_stalls;
  --size_;
}

double Market::FindCheapest(std::string item_name) {
  bool found = false;
  double cheapest = 0.0;

  for (unsigned int i = 0; i < size_; ++i) {
    try {
      Item item = stalls_[i].GetItem(item_name);
      if (!found || item.price < cheapest) {
        cheapest = item.price;
        found = true;
      }
    } catch (const std::invalid_argument) {
    }
  }

  if (!found) {
    throw std::invalid_argument("dne");
  }

  return cheapest;
}

void Market::Free() {
  delete[] stalls_;
  stalls_ = nullptr;
  size_ = 0;
}
void Market::CopyData(const Market& other) {
  if (this == &other) {
    return;
  }

  Stall* new_stalls = nullptr;
  if (other.size_ > 0) {
    new_stalls = new Stall[other.size_];
    for (unsigned int i = 0; i < other.size_; ++i) {
      new_stalls[i] = other.stalls_[i];
    }
  }

  for (unsigned int i = 0; i < size_; i++) {
    stalls_[i].Free();
  }

  delete stalls_;
  size_ = other.size_;
}
