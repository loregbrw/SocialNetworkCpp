#pragma once
#include <string>
#include <ctime>
#include <memory>

namespace social
{
    class User;

    class Message
    {
    private:
        int id;
        std::string content;
        std::time_t send_date;

        int sender_id;
        int receiver_id;

        static int next_id;

    public:
        Message(int sender_id, int receiver_id, const std::string &content);
        int get_id() const;
        const std::string &get_content() const;
        std::time_t get_send_date() const;
        std::string date_string() const;
        int get_sender_id() const;
        int get_receiver_id() const;

        void print() const;
    };
}