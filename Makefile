# NymphCast Client NPAPI plugin


export TOP := $(CURDIR)

ifndef ARCH
ARCH := $(shell g++ -dumpmachine)/
endif

CXX ?= g++
CC ?= gcc
STRIP = strip
MAKEDIR = mkdir -p
RM = rm

OUTPUT := nymphcastclient_npapi
VERSION := 0.2

# Use -soname on Linux/BSD, -install_name on Darwin (MacOS).
SONAME = -soname
LIBNAME = $(OUTPUT).so.$(VERSION)
ifeq ($(shell uname -s),Darwin)
	SONAME = -install_name
	LIBNAME = $(OUTPUT).0.dylib
endif

INCLUDE := -I src

CXXFLAGS += $(INCLUDE) -g3 -std=c++17 -O0
SHARED_FLAGS := -fPIC -shared -Wl,$(SONAME),$(LIBNAME)
LIBS := -lnymphrpc -lPocoNet -lPocoUtil -lPocoFoundation -lPocoJSON 
LDFLAGS += $(LIBS)

ifeq ($(CXX),g++)
	CXXFLAGS += -fext-numeric-literals
endif

ifdef OS
	CXXFLAGS := $(CXXFLAGS) -DPOCO_WIN32_UTF8
	LIBS += -lws2_32
endif

SOURCES := $(wildcard src/*.cpp)
SHARED_OBJECTS := $(addprefix obj/shared/$(ARCH),$(notdir) $(SOURCES:.cpp=.o))

all: lib

lib: makedir lib/$(ARCH)$(LIBNAME)

obj/shared/$(ARCH)%.o: %.cpp
	$(CXX) -c -o $@ $< $(CXXFLAGS) $(SHARED_FLAGS) $(LDFLAGS)
	
lib/$(ARCH)$(LIBNAME): $(SHARED_OBJECTS)
	$(CXX) -o $@ $(CXXFLAGS) $(SHARED_FLAGS) $(SHARED_OBJECTS) $(LDFLAGS)
	
makedir:
	$(MAKEDIR) lib/$(ARCH)
	$(MAKEDIR) obj/shared/$(ARCH)src

clean:
	$(RM) $(SHARED_OBJECTS)
