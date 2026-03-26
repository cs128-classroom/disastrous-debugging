#ifndef MYCLASS_GRADER_SUPPORT_H
#define MYCLASS_GRADER_SUPPORT_H

#include <string>
#include <vector>
#include "market.hpp"
#include "stall.hpp"

namespace sol {
  template <class Tag>
  struct stowed {
    static typename Tag::type value;
  };

  template <class Tag>
  typename Tag::type stowed<Tag>::value;

  template <class Tag, typename Tag::type x>
  class stow_private {
    stow_private() { stowed<Tag>::value = x; }
    static stow_private instance;
  };

  template <class Tag, typename Tag::type x>
  stow_private<Tag, x> stow_private<Tag, x>::instance;


  // Tags for Stall

  // Tag for name
  struct name_tag {
    typedef std::string (Stall::*type);
  };

   // Tag for inventory_
  struct inventory_tag {
    typedef Item* (Stall::*type);
  };

  // Tag for size_
  struct stall_size_tag {
    typedef unsigned int (Stall::*type);
  };

  // Tag for revenue_
  struct revenue_tag {
    typedef double (Stall::*type);
  };

  // Tags for Market

  // Tag for stalls_
  struct stalls_tag {
    typedef Stall*(Market::*type);
  };

  // Tag for size_
  struct market_size_tag {
    typedef unsigned int(Market::*type);
  };

  // Explicit instantiations to stow private member pointers, one needed for each variable:
  template class stow_private<
      name_tag,
      &Stall::name_>;
  
  template class stow_private<
      inventory_tag,
      &Stall::inventory_>;

  template class stow_private<
      stall_size_tag,
      &Stall::size_>;

  template class stow_private<
      revenue_tag,
      &Stall::revenue_>;

  template class stow_private<
    stalls_tag,
    &Market::stalls_>;

  template class stow_private<
    market_size_tag,
    &Market::size_>;

} // namespace sol

#endif // MYCLASS_GRADER_SUPPORT_H