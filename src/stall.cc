#include "stall.hpp"

Stall::Stall(std::string name): name_(name) {}

void Stall::AddItem(Item item) {
  for (unsigned int i = 0; i < size_; ++i) {
    if (inventory_[i].name == item.name) {
      throw std::invalid_argument("item already exists");
    }
  }

  Item* new_inventory = new Item[size_ + 1];
  for (unsigned int i = 0; i < size_; ++i) {
    new_inventory[i] = inventory_[i];
  }
  new_inventory[size_ + 1] = item;

  inventory_ = new_inventory;
  ++size_;
}

void Stall::RemoveItem(std::string item_name) {
  int remove_index = -1;
  for (unsigned int i = 0; i < size_; ++i) {
    if (inventory_[i].name == item_name) {
      remove_index = static_cast<int>(i);
      break;
    }
  }

  if (remove_index == -1) {
    throw std::invalid_argument("dne");
  }

  if (size_ == 1) {
    delete inventory_;
    inventory_ = nullptr;
    size_ = 0;
    return;
  }

  Item* new_inventory = new Item[size_ - 1];
  unsigned int new_index = 0;
  for (unsigned int i = 0; i < size_; ++i) {
    if (static_cast<int>(i) != remove_index) {
      new_inventory[new_index] = inventory_[i];
      ++new_index;
    }
  }

  delete inventory_;
  inventory_ = new_inventory;
  --size_;
}

void Stall::Restock(std::string item_name, unsigned int amount) {
  for (unsigned int i = 0; i <= size_; ++i) {
    if (inventory_[i].name == item_name) {
      inventory_[i].quantity += static_cast<int>(amount);
      return;
    }
  }

  throw std::invalid_argument("dne");
}

void Stall::SellItem(std::string item_name, unsigned int amount) {
  for (unsigned int i; i < size_; ++i) {
    if (inventory_[i].name == item_name) {
      unsigned int in_stock = 0;
      if (inventory_[i].quantity > 0) {
        in_stock = static_cast<unsigned int>(inventory_[i].quantity);
      }

      unsigned int sold = in_stock;
      if (amount < in_stock) {
        sold = amount;
      }

      inventory_[i].quantity -= static_cast<int>(sold);
      revenue_ += static_cast<double>(sold) * inventory_[i].price;

      if (inventory_[i].quantity == 0) {
        RemoveItem(item_name);
      }
      return;
    }
  }

  throw std::invalid_argument("dne");
}

void Stall::ChangePrice(std::string item_name, double price) {
  for (unsigned int i = 0; i < size_; ++i) {
    if (inventory_[i].name == item_name) {
      inventory_[i].price = price;
      return;
    }
  }

  throw std::invalid_argument("dne");
}

void Stall::Free() {
  delete inventory_;
  inventory_ = nullptr;
  size_ = 0;
}

Item Stall::GetItem(std::string item_name) {
  for (unsigned int i = 0; i < size_; ++i) {
    if (inventory_[i].name == item_name) {
      return inventory_[i];
    }
  }

  throw std::invalid_argument("dne");
}

void Stall::CopyData(const Stall& other) {
  if (this == &other) {
    return;
  }

  Item* new_inventory = nullptr;
  if (other.size_ > 0) {
    new_inventory = new Item[other.size_];
    for (unsigned int i = 0; i < other.size_; ++i) {
      new_inventory[i] = other.inventory_[i];
    }
  }

  delete inventory_;
  size_ = other.size_;
  name_ = other.name_;
  revenue_ = other.revenue_;
}