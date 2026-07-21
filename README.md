# node_tui_rag_18

 Version: 0.9.1

 Author  :

 date    : 2026/07/19

 update : 2026/07/20

***

node C++ Windows , RAG PGVector + TUI OpenRouter

* PGVector database
* OpenRouter
* embedding : Gemini-embedding-001
* node 24
* LLVM CLang
* Visual studio 2026 community
* nmake
* C/C++
* windows

***
## Image

* RAG APP

![img1](/images/node_tui_rag_18.png)

***
### related

* Ink

https://github.com/vadimdemedes/ink

* openrouter

https://openrouter.ai/

https://openrouter.ai/models

***
* .env

```
OPENROUTER_API_KEY=
OPENROUTER_MODEL=deepseek/deepseek-v4-flash
GEMINI_API_KEY=
```

***
* include/MyConfig.hpp
* pg connect set
```
    std::string DB_HOST = "localhost";
    std::string DB_NAME = "mydb";
    std::string DB_USER = "root";
    std::string DB_PASSWORD = "admin";
```

* src-ts\pgvector.ts
* pg connect , set
```
	host: "localhost",
	port: 5432,
	user: "root",
	password: "admin",
	database: "mydb",
```

***
* vcpkg install

```
vcpkg install nlohmann-json:x64-windows
vcpkg install curl:x64-windows
vcpkg install cpr:x64-windows
```

***
* Makefile
* include PATH etc, change

```
CXX = clang++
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
```

***
* C++ build
```
nmake all
```

***
* npm add
```
npm i
```
***
* table: table.sql

***
* embed
```
npx tsx .\src-ts\embed.ts
```


***
* TUI app start
```
npm run start
```

***
### blog

https://zenn.dev/knaka0209/scraps/120ae4ec1d28af

