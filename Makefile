CXX = clang++
#CXX = g++
CXXFLAG_1= -I./include -I/prog/vcpkg/installed/x64-windows/include
CXXFLAG_2= -I/prog/postgresql-18.3-2/pgsql/include
CXXFLAG_LIB_1= -L/prog/postgresql-18.3-2/pgsql/lib
CXXFLAG_LIB_2= -L/prog/vcpkg/installed/x64-windows/lib -llibcurl -llibpq -lcpr

CXXFLAGS = -shared -std=c++17 $(CXXFLAG_1) $(CXXFLAG_2) $(CXXFLAG_LIB_1) $(CXXFLAG_LIB_2)

TARGET = sample.dll

all: $(TARGET)

$(TARGET): sample.o pgvector_client.o
    $(CXX) $(CXXFLAGS) sample.o pgvector_client.o -o $(TARGET)

pgvector_client.o: src/pgvector_client.cpp
    $(CXX) $(CXXFLAGS) -c src/pgvector_client.cpp

sample.o: sample.cpp
    $(CXX) $(CXXFLAGS) -c sample.cpp

clean:
    del *.o sample.dll