Bin = bin
target = $(Bin)/main

# src = src/main.cpp $(wildcard src/move/*/*.cpp) $(wildcard src/utils/*.cpp)
src = src/main.cpp $(wildcard src/optimize/*.cpp) $(wildcard src/utils/*.cpp)
obj = $(patsubst src/%.cpp, obj/%.o, $(src))

$(target):$(obj)
	g++ -o $@ -W -g -std=c++17 $^

obj/%.o: src/%.cpp
	mkdir -p $(@D)
	g++ -W -Wno-implicit-fallthrough -g -std=c++17 -c $^ -o $@

bin/:
	mkdir bin

clean:
	rm -rf $(target)
	rm -rf $(obj)