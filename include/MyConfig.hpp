#pragma once

#include <iostream>

class MyConfig {
private:
    std::string m_name = "";

public:
    std::string DB_HOST = "localhost";
    std::string DB_NAME = "mydb";
    std::string DB_USER = "root";
    std::string DB_PASSWORD = "admin";

    explicit MyConfig(std::string str){}
    ~MyConfig() {}
};
