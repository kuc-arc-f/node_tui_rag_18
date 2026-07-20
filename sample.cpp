#include <windows.h>
#include <iostream>
#include <string>
#include <shellapi.h>    // CommandLineToArgvW
#include <fcntl.h>       // _O_U16TEXT
#include <io.h>          // _setmode

#include "include/dotenv.h"
#include "include/my_rag.hpp"
#include "include/MyRagAdd.hpp"

#pragma comment(lib, "shell32.lib")

// extern "C" でC言語リンクとし、__declspec(dllexport) でエクスポート
extern "C" {

    __declspec(dllexport) int embed() 
    {
        int ret = 0;
        dotenv env(".env");
        _setmode(_fileno(stdout), _O_U16TEXT);
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        std::string resp;
        std::string api_key = env.get("GEMINI_API_KEY", "");
        if(api_key == ""){
            resp="error , GEMINI_API_KEY none.";
            return -1;
        }
        //std::cout << "api_key=" << api_key << std::endl;
        MyRagAdd rLib("");
        ret = rLib.embed(api_key);

        return ret;
    }

    __declspec(dllexport) const char* rag_search(const char* input)
    {
        dotenv env(".env");
        // ① stdout をワイド文字モードに切り替え
        _setmode(_fileno(stdout), _O_U16TEXT);

        // ② コンソールの出力コードページを UTF-8 に設定
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
           
        //std::string db_host = env.get("DB_HOST", "localhost");
        //std::cout << "Database Host: " << db_host << std::endl;        
        std::string resp;
        std::string api_key = env.get("GEMINI_API_KEY", "");
        if(api_key == ""){
            resp="error , GEMINI_API_KEY none.";
            return resp.c_str();
        }
        std::string open_api_key = env.get("OPENROUTER_API_KEY");
        if (open_api_key == "") {
            resp="error , OPENROUTER_API_KEY none.";
            return resp.c_str();
        }        
        std::string open_model = env.get("OPENROUTER_MODEL");
        if (open_model == "") {
            resp="error , OPENROUTER_MODEL none.";
            return resp.c_str();
        }

        std::string query = input;
        MyRag rLib("");
        resp = rLib.rag_search(query,  api_key , open_api_key, open_model);
        return resp.c_str();
    }

    __declspec(dllexport) int add(int a, int b) {
        return a + b;
    }

    __declspec(dllexport) double multiply(double a, double b) {
        return a * b;
    }

    __declspec(dllexport) const char* get_message()
    {
        return "Hello World";
    }

    __declspec(dllexport) const char* greet(const char* name)
    {
        static std::string msg;
        msg = "Hello ";
        msg += name;
        return msg.c_str();
    }

}