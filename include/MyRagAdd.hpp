#pragma once

#include <iostream>

#include "MyConfig.hpp"
#include "my_rag.hpp"
#include "pgvector_client.h"

const std::wstring DATA_PATH= L"./data";

// 1ファイル分のデータを保持する構造体
struct TextFile {
    std::string filename;
    std::vector<std::string> lines;
};

class MyRagAdd {
private:
    std::string m_name;

    public:
    explicit MyRagAdd(std::string str){}

    ~MyRagAdd() {}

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

    // .txt ファイルを読み込んで行を返す
    TextFile loadTextFile(const std::filesystem::path& filepath) {
        TextFile tf;
        tf.filename = filepath.filename().string();

        std::ifstream ifs(filepath);
        if (!ifs.is_open()) {
            std::cerr << "[警告] ファイルを開けません: " << filepath << "\n";
            return tf;
        }

        std::string line;
        while (std::getline(ifs, line)) {
            tf.lines.push_back(line);
        }
        return tf;
    }  
    /**
    *
    * @param
    *
    * @return
    */
    void vector_add(std::vector<float> embedding, std::string content) {
        try {
            MyConfig cLib("");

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

            // =====================================================
            //  3. サンプルベクトルを登録
            // =====================================================
            std::wcout << L"\n--- ベクトル登録 ---\n";
            client.insertEmbedding(content, embedding);

        }
        catch (const std::exception& ex) {
            std::cerr << ex.what() << std::endl;
        }
    }    
    
    /**
    *
    * @param
    *
    * @return
    */
    int embed_add(std::string query, std::string api_key) {
        int ret = 0;
        try {
            MyRag rLib("");
            auto embedding = rLib.getGeminiEmbedding(api_key, query);
            std::wcout << L"Embedding dimensions: " << embedding.size() << std::endl;
            //std::cout << "Embedding dimensions: " << embedding.size() << std::endl;
            vector_add(embedding, query);
        }
        catch (const std::exception& e) {
            std::wcout << L"Error , main \n";
            return 1;
        }
        return 0;
    }

    // 読み込んだデータを表示する
    void printTextFiles(const std::vector<TextFile>& files, std::string api_key) {
        for (const auto& tf : files) {
            std::wcout << L"========================================\n";
            std::wcout << L"line-count      : " << tf.lines.size() << L"\n";
            std::wcout << L"----------------------------------------\n";
            std::string target = "";
            for (size_t i = 0; i < tf.lines.size(); ++i) {
                //std::cout << "[" << i + 1 << "] " << tf.lines[i] << "\n";
                std::string tmp = tf.lines[i] + "\n";
                target.append(tmp);
            }
            std::wstring w_str = StringToWString(target);
            //std::wcout <<  w_str << "\n";
            int resp = embed_add(target, api_key);
            //std::wcout << L"resp=" << resp << L"\n";
        }
        std::wcout << L"========================================\n";
    }        

    int embed(std::string api_key){
        try{
            std::wcout << L"#embed-start====\n";
            std::wstring dirPath = DATA_PATH;
            if (!std::filesystem::exists(dirPath) || !std::filesystem::is_directory(dirPath)) {
                std::wcerr << L"[ERROR] folder none: " << dirPath << L"\n";
                return 1;
            }
            //std::wcout << L"対象フォルダ: " << std::filesystem::absolute(dirPath) << L"\n\n";
            std::wcout << L"read_files: " << std::filesystem::absolute(dirPath) << L"\n\n";

            std::vector<TextFile> allFiles;

            // フォルダ内の .txt ファイルをすべて列挙
            for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
                if (entry.is_regular_file() &&
                    (entry.path().extension() == ".txt" || entry.path().extension() == ".md")) {
                    TextFile tf = loadTextFile(entry.path());
                    allFiles.push_back(std::move(tf));
                }
            }
            if (allFiles.empty()) {
                std::wcout << L"error , none .txt file\n";
                return 0;
            }
            std::wcout << L"read-file-count: " << allFiles.size() << L"\n\n";
            printTextFiles(allFiles , api_key);
            return 0;            
        } catch (const json::exception& e) {
            std::wcout << e.what() << std::endl;
            return -1;
        }

    }

};
