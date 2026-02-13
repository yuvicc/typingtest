CXX       = g++
CXXFLAGS  = -std=c++17 -Wall -Wextra -Wpedantic -O2
LDFLAGS   = -lncurses
TARGET    = typingtest
SRCDIR    = src
INCDIR    = include
BUILDDIR  = build

SOURCES   = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS   = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(SOURCES))

.PHONY: all clean install debug

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c -o $@ $<

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

debug: CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -O0 -DDEBUG
debug: clean all

clean:
	rm -rf $(BUILDDIR) $(TARGET)

install: all
	install -m 755 $(TARGET) /usr/local/bin/$(TARGET)

uninstall:
	rm -f /usr/local/bin/$(TARGET)
