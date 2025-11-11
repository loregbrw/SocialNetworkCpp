#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <iostream>

namespace social
{

    class Comment
    {
    private:
        int id;
        std::string text;
        std::time_t date;

        static int next_id;

    public:
        Comment(const std::string &text);
        int get_id() const;
        const std::string &get_text() const;
        std::time_t get_date() const;
        std::string date_string() const;

        void print() const;
    };

}