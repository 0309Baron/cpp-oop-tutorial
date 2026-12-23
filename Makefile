CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

# 檔名以數字開頭的 .cpp 都是獨立的程式
SINGLES := $(sort $(wildcard [0-9]*/[0-9]*.cpp)) \
           $(sort $(filter-out solutions/10_fund.cpp,$(wildcard solutions/*.cpp)))
BINS    := $(SINGLES:%.cpp=build/%) \
           build/01-class-and-object/split_demo \
           build/10-final-project/portfolio \
           build/solutions/10_fund

.PHONY: all run clean

all: $(BINS)

run: all
	@for b in $(BINS); do echo "=== $$b"; ./$$b || exit 1; echo; done

build/01-class-and-object/split_demo: $(wildcard 01-class-and-object/split/*)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

build/10-final-project/portfolio: $(wildcard 10-final-project/*.cpp 10-final-project/*.h)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

build/solutions/10_fund: solutions/10_fund.cpp 10-final-project/Asset.cpp 10-final-project/Portfolio.cpp $(wildcard 10-final-project/*.h)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

build/%: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf build
