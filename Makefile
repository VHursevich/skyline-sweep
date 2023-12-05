CXXFLAGS = -Wall -Wextra -pedantic -std=c++17 -O2

skyline-sweep: sunlight.cpp skyline.hpp shadows.hpp placement.hpp
	$(CXX) $(CXXFLAGS) $< -o $@

check: test.cpp skyline.hpp
	$(CXX) $(CXXFLAGS) test.cpp -o $@

check-sun: test_sun.cpp skyline.hpp shadows.hpp placement.hpp
	$(CXX) $(CXXFLAGS) test_sun.cpp -o $@

.PHONY: test demo
test: check check-sun skyline-sweep
	./check
	./check-sun
	python3 test_section.py

demo: skyline-sweep
	./skyline-sweep 8 < terrace.txt
