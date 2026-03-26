CXX=clang++
INCLUDES=-Iincludes/
CXXFLAGS=-std=c++20 -O0 -gdwarf-4 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined,implicit-conversion,local-bounds -fno-omit-frame-pointer -fno-optimize-sibling-calls -fsanitize-address-use-after-return=always -Wno-error=unused-parameter $(INCLUDES)

exec: bin/exec
tests: bin/tests

bin/exec: ./src/driver.cc ./includes/item.hpp ./includes/stall.hpp ./includes/market.hpp ./src/stall.cc ./src/market.cc
	$(CXX) $(CXXFLAGS) ./src/driver.cc ./src/stall.cc ./src/market.cc   -o $@

bin/tests: ./includes/item.hpp ./includes/stall.hpp ./includes/market.hpp ./src/stall.cc ./src/market.cc ./tests/tests.cc 
	$(CXX) -std=c++20 -Iincludes -gdwarf-4 -fstandalone-debug -O0 -Wall -Wextra -pedantic ./tests/tests.cc ./src/stall.cc ./src/market.cc -o $@

.DEFAULT_GOAL := exec
.PHONY: clean exec tests

clean:
	rm -fr bin/* obj/*