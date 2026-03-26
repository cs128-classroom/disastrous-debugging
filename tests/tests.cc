// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <stdexcept>

#include "grader_support.hpp"
#include "market.hpp"
#include "stall.hpp"
#include "item.hpp"

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

constexpr double kTol = 0.1;

bool operator==(const Item& lhs, const Item& rhs) {
  return lhs.name == rhs.name && fabs(lhs.price - rhs.price) < kTol &&
         lhs.quantity == rhs.quantity;
}

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

// Stall test cases

TEST_CASE("Stall Constructor", "[stall][constructor]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  REQUIRE(inventory == nullptr);
  REQUIRE(size == 0);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall AddItem", "[stall][additem]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);

  REQUIRE(size == 1);
  REQUIRE(inventory[0] == apples);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));

  Item oranges = {"oranges", 0.82, 8};
  stall.AddItem(oranges);

  REQUIRE(size == 2);
  REQUIRE(inventory[1] == oranges);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));

  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);

  REQUIRE(size == 3);
  REQUIRE(inventory[2] == pears);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall AddItem Existing Item", "[stall][additem]") {
  Stall stall = Stall("test");

  Item apples = {"apples", 0.99, 5};
  Item apples2 = {"apples", 1234, 100};
  stall.AddItem(apples);
  REQUIRE_THROWS(stall.AddItem(apples));
  REQUIRE_THROWS(stall.AddItem(apples2));
}

TEST_CASE("Stall RemoveItem", "[stall][removeitem]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  stall.RemoveItem("apples");

  REQUIRE(size == 0);
  REQUIRE(inventory == nullptr);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));

  stall.AddItem(apples);
  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);
  stall.RemoveItem("pears");

  REQUIRE(size == 1);
  REQUIRE(inventory[0] == apples);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall RemoveItem Does Not Exist", "[stall][removeitem]") {
  Stall stall = Stall("test");

  REQUIRE_THROWS(stall.RemoveItem("aa"));
  REQUIRE_THROWS(stall.RemoveItem("test"));
  REQUIRE_THROWS(stall.RemoveItem("apples"));
}

TEST_CASE("Stall Restock", "[stall][restock]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;
  
  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  stall.Restock("apples", 5);

  apples.quantity = 10;

  REQUIRE(size == 1);
  REQUIRE(inventory[0] == apples);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));

  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);
  stall.Restock("pears", 0);

  REQUIRE(size == 2);
  REQUIRE(inventory[1] == pears);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall Restock Does Not Exist", "[stall][restock]") {
  Stall stall = Stall("test");

  REQUIRE_THROWS(stall.Restock("aa", 2));
  REQUIRE_THROWS(stall.Restock("test", 100));
  REQUIRE_THROWS(stall.Restock("apples", 0));
}

TEST_CASE("Stall SellItem", "[stall][sellitem]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  stall.SellItem("apples", 2);

  apples.quantity = 3;

  REQUIRE(size == 1);
  REQUIRE(inventory[0] == apples);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(1.98, kTol));

  stall.SellItem("apples", 3);
  REQUIRE(size == 0);
  REQUIRE(inventory == nullptr);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(4.95, kTol));

  stall.AddItem(apples);
  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);
  stall.SellItem("pears", 1);

  pears.quantity = 2;

  REQUIRE(size == 2);
  REQUIRE(inventory[0] == apples);
  REQUIRE(inventory[1] == pears);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(6.07, kTol));
}

TEST_CASE("Stall SellItem Over Item Quantity", "[stall][sellitem]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  stall.SellItem("apples", 100);

  REQUIRE(size == 0);
  REQUIRE(inventory == nullptr);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(4.95, kTol));
}

TEST_CASE("Stall SellItem Does Not Exist", "[stall][sellitem]") {
  Stall stall = Stall("test");

  REQUIRE_THROWS(stall.SellItem("aa", 2));
  REQUIRE_THROWS(stall.SellItem("test", 100));
  REQUIRE_THROWS(stall.SellItem("apples", 0));
}

TEST_CASE("Stall ChangePrice", "[stall][changeprice]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);
  stall.ChangePrice("apples", 0.01);

  apples.price = 0.01;

  REQUIRE(size == 2);
  REQUIRE(inventory[0] == apples);
  REQUIRE(inventory[1] == pears);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall ChangePrice Does Not Exist", "[stall][changeprice]") {
  Stall stall = Stall("test");

  REQUIRE_THROWS(stall.ChangePrice("aa", 2.01));
  REQUIRE_THROWS(stall.ChangePrice("test", 100.924));
  REQUIRE_THROWS(stall.ChangePrice("apples", 0.01));
}

TEST_CASE("Stall GetItem", "[stall][getitem]") {
  Stall stall = Stall("test");
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);

  REQUIRE(stall.GetItem("apples") == apples);
  REQUIRE(stall.GetItem("pears") == pears);
  REQUIRE(size == 2);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Stall GetItem Does Not Exist", "[stall][getitem]") {
  Stall stall = Stall("test");

  REQUIRE_THROWS(stall.GetItem("aa"));
  REQUIRE_THROWS(stall.GetItem("test"));
  REQUIRE_THROWS(stall.GetItem("apples"));
}

TEST_CASE("Stall Free", "[stall][free]") {
  Stall stall = Stall("test");
  auto& inventory = stall.*sol::stowed<sol::inventory_tag>::value;
  auto& size = stall.*sol::stowed<sol::stall_size_tag>::value;
  auto& revenue = stall.*sol::stowed<sol::revenue_tag>::value;

  Item apples = {"apples", 0.99, 5};
  stall.AddItem(apples);
  Item pears = {"pears", 1.12, 3};
  stall.AddItem(pears);
  stall.SellItem("pears", 1);

  stall.Free();

  REQUIRE(inventory == nullptr);
  REQUIRE(size == 0);
  REQUIRE_THAT(revenue, Catch::Matchers::WithinAbs(0, kTol));
}

// Market test cases

TEST_CASE("Market Constructor", "[market][constructor]") {
  Market market = Market();
  auto& stalls = market.*sol::stowed<sol::stalls_tag>::value;
  auto& size = market.*sol::stowed<sol::market_size_tag>::value;

  REQUIRE(stalls == nullptr);
  REQUIRE(size == 0);
}

TEST_CASE("Market AddStall", "[market][addstall]") {
  Market market = Market();
  auto& stalls = market.*sol::stowed<sol::stalls_tag>::value;
  auto& size = market.*sol::stowed<sol::market_size_tag>::value;

  Stall stall1 = Stall("test");
  market.AddStall(stall1);

  REQUIRE(size == 1);

  auto& market_stall1_name =
      stalls[0].*sol::stowed<sol::name_tag>::value;
  auto& market_stall1_inventory =
      stalls[0].*sol::stowed<sol::inventory_tag>::value;
  auto& market_stall1_size =
      stalls[0].*sol::stowed<sol::stall_size_tag>::value;
  auto& market_stall1_revenue =
      stalls[0].*sol::stowed<sol::revenue_tag>::value;

  REQUIRE(market_stall1_name == "test");
  REQUIRE(market_stall1_inventory == nullptr);
  REQUIRE(market_stall1_size == 0);
  REQUIRE_THAT(market_stall1_revenue, Catch::Matchers::WithinAbs(0, kTol));

  Stall stall2 = Stall("the second one");
  Item apples = {"apples", 0.50, 100};
  stall2.AddItem(apples);
  market.AddStall(stall2);

  REQUIRE(size == 2);

  auto& market_stall2_name = stalls[1].*sol::stowed<sol::name_tag>::value;
  auto& market_stall2_inventory = stalls[1].*sol::stowed<sol::inventory_tag>::value;
  auto& market_stall2_size = stalls[1].*sol::stowed<sol::stall_size_tag>::value;
  auto& market_stall2_revenue = stalls[1].*sol::stowed<sol::revenue_tag>::value;

  REQUIRE(market_stall2_name == "the second one");
  REQUIRE(market_stall2_inventory[0] == apples);
  REQUIRE(market_stall2_size == 1);
  REQUIRE_THAT(market_stall2_revenue, Catch::Matchers::WithinAbs(0, kTol));
}

TEST_CASE("Market AddStall Existing Item", "[market][addstall]") {
  Market market = Market();

  Stall stall1 = Stall("test");
  market.AddStall(stall1);
  Stall stall2 = Stall("test");

  REQUIRE_THROWS(market.AddStall(stall1));
  REQUIRE_THROWS(market.AddStall(stall2));
}

TEST_CASE("Market RemoveStall", "[market][removestall]") {
  Market market = Market();
  auto& stalls = market.*sol::stowed<sol::stalls_tag>::value;
  auto& size = market.*sol::stowed<sol::market_size_tag>::value;

  Stall stall1 = Stall("test");
  market.AddStall(stall1);
  market.RemoveStall("test");

  REQUIRE(stalls == nullptr);
  REQUIRE(size == 0);

  Stall stall2 = Stall("the second one");
  stall2.AddItem({"apples", 0.50, 100});
  market.AddStall(stall2);
  market.RemoveStall("the second one");

  REQUIRE(stalls == nullptr);
  REQUIRE(size == 0);
}

TEST_CASE("Market RemoveStall Does Not Exist", "[market][removestall]") {
  Market market = Market();

  REQUIRE_THROWS(market.RemoveStall("aa"));
  REQUIRE_THROWS(market.RemoveStall("test"));
  REQUIRE_THROWS(market.RemoveStall("apples"));
}

TEST_CASE("Market FindCheapest", "[market][findcheapest]") {
  Market market = Market();
  Stall stall1 = Stall("1");
  stall1.AddItem({"apples", 0.01, 99});
  Stall stall2 = Stall("2");
  stall2.AddItem({"apples", 0.52, 10});
  Stall stall3 = Stall("3");
  stall3.AddItem({"apples", 0.99, 67});
  Stall stall4 = Stall("4");
  stall4.AddItem({"apples", 0.01, 1});
  market.AddStall(stall1);
  market.AddStall(stall2);
  market.AddStall(stall3);
  market.AddStall(stall4);

  REQUIRE_THAT(market.FindCheapest("apples"),
               Catch::Matchers::WithinAbs(0.01, kTol));
}

TEST_CASE("Market FindCheapest Does Not Exist", "[market][findcheapest]") {
  Market market = Market();

  REQUIRE_THROWS(market.FindCheapest("apples"));

  Stall stall = Stall("test");
  stall.AddItem({"apples", 0.01, 99});
  market.AddStall(stall);

  REQUIRE_THROWS(market.FindCheapest("pears"));
}

TEST_CASE("Market Free", "[market][free]") {
  Market market = Market();
  auto& stalls = market.*sol::stowed<sol::stalls_tag>::value;
  auto& size = market.*sol::stowed<sol::market_size_tag>::value;

  Stall stall = Stall("test");
  stall.AddItem({"apples", 0.01, 99});
  market.AddStall(stall);

  market.Free();
  REQUIRE(size == 0);
  REQUIRE(stalls == nullptr);
}

/////////////////////////////////////////////////////////////////////////////////////////////