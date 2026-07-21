#pragma once
#include <windows.h>
#include <winhttp.h>
#include <cpr/cpr.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <nlohmann/json.hpp> // nlohmann/jsonが必要です

#include "MyConfig.hpp"
#include "pgvector_client.h"
#include "openrouter_client.hpp"

#pragma comment(lib, "winhttp.lib")

using json = nlohmann::json;

struct ChatQuery {
    std::string role;
    std::string content;
};
// これ一行で、QueryReq <=> json の変換が魔法のように可能になります
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ChatQuery, role, content)

struct ChatRequest {
    std::string model;
    std::vector<ChatQuery> messages;
    double temperature;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ChatRequest, model, messages, temperature)


// UTF-8文字列をワイド文字列(LPCWSTR)に変換するヘルパー
std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    std::wstring wide(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &wide[0], len);
    if (!wide.empty() && wide.back() == L'\0') wide.pop_back();
    return wide;
}

std::string extractContent(const std::string& jsonStr)
{
    try {
        auto j = nlohmann::json::parse(jsonStr);
        return j["choices"][0]["message"]["content"].get<std::string>();
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] JSON parse: " << e.what() << "\n";
        return "";
    }
}

class MyRag {
private:
    std::string m_name;

public:
    explicit MyRag(std::string str){}

    ~MyRag() {}

    std::wstring StringToWString(const std::string& str)
    {
        if (str.empty()) return L"";

        int size_needed = MultiByteToWideChar(
            CP_UTF8, 0,
            str.c_str(), (int)str.size(),
            NULL, 0
        );

        std::wstring wstr(size_needed, 0);

        MultiByteToWideChar(
            CP_UTF8, 0,
            str.c_str(), (int)str.size(),
            &wstr[0], size_needed
        );

        return wstr;
    }

    // Gemini Embedding API から埋め込みベクトルを取得する関数
    std::vector<float> getGeminiEmbedding(const std::string& apiKey, const std::string& text) {
        std::vector<float> ret;
        const std::string url = "https://generativelanguage.googleapis.com/v1beta/models/gemini-embedding-001:embedContent";
        
        // リクエストボディの構築
        json requestBody = {
            {"model", "models/gemini-embedding-001"},
            {"content", {
                {"parts", {{{"text", text}}}}
            }}
        };

        cpr::Response r = cpr::Post(
            cpr::Url{url},
            cpr::Header{{"Content-Type", "application/json"}, 
                        {"x-goog-api-key", apiKey}},
            cpr::Body{requestBody.dump()}
        );

        // レスポンスのパースと embedding 配列の抽出
        try {
            if (r.status_code != 200) {
                std::wcout << "error , status_code:" << r.status_code << std::endl;
                throw std::runtime_error("API request failed with status ");
            }

            json response = json::parse(r.text);
            std::vector<float> embedding = response["embedding"]["values"]
                                                .get<std::vector<float>>();
            return embedding;
        } catch (const json::exception& e) {
            //throw std::runtime_error(std::string("JSON parse error: ") + e.what() + 
            //                         "\nRaw response: " + r.text);
            std::wcout << e.what() << std::endl;
            return ret;
        }
    }

    std::string getStringResult(const std::vector<SearchResult>& results,
                    const std::string& title)
    {
        std::string ret = "";
        int rank = 1;
        std::string matches = "";
        for (const auto& r : results) {
            //std::wcout << L"r.id=" << r.id << L"\n";
            //std::wcout << L"r.distance=" << r.distance << L"\n";
            if (r.distance < 0.4) {
                matches = r.label;
            }        
        }
        ret = matches;
        return ret;
    }    

    std::string get_embed(std::string query){
        std::string ret = "";
        try{
            const char* api_key = std::getenv("GEMINI_API_KEY");
            if (api_key != nullptr) {
            }else{
                std::cerr << "Error: GEMINI_API_KEY environment variable not set" << std::endl;
                return ret;
            }      
            auto embeddings = getGeminiEmbedding(api_key, query);
            //std::cout << "vlen=" << embeddings.size() << std::endl;
            std::string out = "";
            for (size_t i = 0; i < embeddings.size(); ++i) {
                std::string s = std::to_string(embeddings[i]); 
                if(i > 0){
                    out += "," + s;
                    //std::cout << "," << s;
                }else{
                    out = "[" + s;
                    //std::cout << s;
                }
            }
            ret = out + "]";
            //for (size_t i = 0; i < 10; ++i) {
                //std::cout << embeddings[i] << std::endl;
            //}

            return ret;
        }  catch (const std::exception& e) {
            std::cout << "Error , get_embed" << std::endl;
        }  
        return ret;
    }
    
    std::string chat_post(std::string query){
        std::string ret = "";
        try{
            const char* api_key = std::getenv("OPENROUTER_API_KEY");
            if (api_key != nullptr) {
            }else{
                std::cerr << "Error: OPENROUTER_API_KEY environment variable not set" << std::endl;
                std::cerr << "Please set it with: export OPENROUTER_API_KEY=your_api_key_here" << std::endl;
                return ret;
            }      
            const char* model_name = std::getenv("OPENROUTER_MODEL");
            if (!model_name) {
                std::cerr << "Error: OPENROUTER_MODEL environment variable not set" << std::endl;
                return ret;
            }      
            OpenRouterClient client(api_key);
            auto response = client.sendChatCompletion(
                model_name,
                query,
                1.0,
                10000
            );

            if (response.has_value()) {
                //std::cout << "Response: " << response.value() << std::endl;
                auto outStr = response.value();
                ret = outStr;
                return ret;
            } else {
                std::cerr << "Failed to get response from API" << std::endl;
                return ret;
            }            
            return ret;
        } catch (const std::exception& e) {
            std::cout << "Error , main" << std::endl;
        }  
        return ret;
    }
    
    std::string rag_search(
        std::string query, 
        std::string api_key ,
        std::string open_api_key , 
        std::string model_name
    ) 
    {
        std::string ret = "";
        try {
            MyConfig cLib("");
            auto embedding = getGeminiEmbedding(api_key, query);
            //std::wcout << L"Embedding dimensions: " << embedding.size() << std::endl;

            PGConnConfig cfg;
            cfg.host = cLib.DB_HOST;
            cfg.port = 5432;
            cfg.dbname = cLib.DB_NAME;
            cfg.user = cLib.DB_USER;
            cfg.password = cLib.DB_PASSWORD;

            PGVectorClient client(cfg);
            // =====================================================
            //  1. 接続
            // =====================================================
            client.connect();
            auto resultsCos   = client.searchCosine(embedding, 1);
            std::string out =  getStringResult(resultsCos, "Cosine-similar");
            //std::wcout << L"out=" << StringToWString(out) << L"\n";
return out;
            std::string out_str = "日本語で、回答して欲しい。 \n要約して欲しい。\n\n";
            std::string resp_str = out;
            if(resp_str.empty()){
                out_str.append("user query: ");
                out_str.append(query);
                out_str.append(" \n");
            }else{
                out_str.append("context:");
                out_str.append(resp_str);
                out_str.append("\n user query: ");
                out_str.append(query);
                out_str.append(" \n");
            }
            //std::wcout << StringToWString(out_str)  << std::endl;   
            OpenRouterClient open_client(open_api_key);
            auto response = open_client.sendChatCompletion(
                model_name,
                out_str,
                1.0,
                2000
            );
            if (response.has_value()) {
                auto outStr = response.value();
                //std::wcout << L" \n AI=" << StringToWString(outStr) << L"\n";
                //std::cout << "Response: " << response.value() << std::endl;
                return outStr;
            } else {
                std::string s_error = "Failed to get , OpenRouterClient response";
                std::cerr << "Failed to get , OpenRouterClient response" << std::endl;
                return ret;
            }                    
            return ret;
        }
        catch (const std::exception& e) {
            std::wcerr << L"\n[ERROR] " << e.what() << L"\n";
            std::wcerr << L"Error , rag_search" << std::endl;
        }
        return ret;
    }    


};
