CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = conmigo
SRCS = main.cpp SocialGraph.cpp
HEADERS = SocialGraph.h

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

.PHONY: clean
