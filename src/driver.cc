#include <iostream>

#include "market.hpp"
#include "stall.hpp"

int main() {

  Market uicon;
  Stall stall1 = Stall("Video Game Fan #1");
  stall1.AddItem({"stickers", 1.00, 30});
  stall1.AddItem({"pins", 10.00, 20});
  stall1.AddItem({"figurines", 59.99, 12});
  Stall stall2 = Stall("Cool Artist");
  stall2.AddItem({"stickers", 1.00, 30});
  stall2.AddItem({"pins", 10.00, 20});
  stall2.AddItem({"prints", 8.50, 50});
  Stall stall3 = Stall("I have a 3D printer");
  stall3.AddItem({"big dragon", 12.99, 5});
  stall3.AddItem({"small dragon", 8.99, 10});
  stall3.AddItem({"octopus", 12.99, 8});
  stall3.AddItem({"slug", 9.99, 50});
  Stall stall4 = Stall("Buy my Books");
  stall4.AddItem({"book", 15.00, 100});
  stall4.AddItem({"slug", 2.86, 900});
  Stall stall5 = Stall("Video Game Fan #2");
  stall5.AddItem({"stickers", 5.00, 28});
  stall5.AddItem({"pins", 20.00, 41});
  stall5.AddItem({"plushies", 19.99, 24});

  stall1.RemoveItem("figurines");
  stall1.Restock("pins", 1);
  stall1.SellItem("pins", 1);
  stall1.ChangePrice("stickers", 2.99);

  uicon.AddStall(stall1);
  uicon.AddStall(stall2);
  uicon.AddStall(stall3);
  uicon.AddStall(stall4);
  uicon.AddStall(stall5);

  std::cout << "Cheapest stickers: " << uicon.FindCheapest("stickers") << std::endl;
  std::cout << "Cheapest prints: " << uicon.FindCheapest("prints") << std::endl;
  std::cout << "Cheapest pins: " << uicon.FindCheapest("pins") << std::endl;


  uicon.RemoveStall("Video Game Fan #1");

  return 0;
}
