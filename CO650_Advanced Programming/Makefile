CXX=g++
CXXFLAGS=-std=c++17 -Iinclude
LDFLAGS=-lws2_32
SRC_CLIENT=src/main.cpp src/Book.cpp src/Member.cpp src/Librarian.cpp src/Library.cpp src/Logger.cpp src/CustomException.cpp src/NetworkClient.cpp
SRC_SERVER=src/EchoServer.cpp

all: bin\client.exe bin\server.exe

bin\client.exe: $(SRC_CLIENT)
	@mkdir -p bin || if not exist bin mkdir bin
	$(CXX) $(CXXFLAGS) $(SRC_CLIENT) -o bin/client.exe $(LDFLAGS)

bin\server.exe: $(SRC_SERVER)
	@mkdir -p bin || if not exist bin mkdir bin
	$(CXX) $(CXXFLAGS) $(SRC_SERVER) -o bin/server.exe $(LDFLAGS)

clean:
	-del /Q bin\*.exe 2>NUL || true
