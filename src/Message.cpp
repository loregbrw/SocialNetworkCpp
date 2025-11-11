#include "Message.h"
#include <iostream>
#include <iomanip>
#include <chrono>

namespace social
{
    int Message::next_id = 1;

    Message::Message(int sender_id, int receiver_id, const std::string &content)
        : id(next_id++), content(content),
          send_date(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())),
          sender_id(sender_id), receiver_id(receiver_id)
    {
    }

    int Message::get_id() const { return id; }
    const std::string &Message::get_content() const { return content; }
    std::time_t Message::get_send_date() const { return send_date; }

    std::string Message::date_string() const
    {
        char buf[64];
        std::tm tm = *std::localtime(&send_date);
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    int Message::get_sender_id() const { return sender_id; }
    int Message::get_receiver_id() const { return receiver_id; }

    void Message::print() const
    {
        std::cout << "Message{id=" << id << ", from=" << sender_id << ", to=" << receiver_id
                  << ", date=" << date_string() << ", content=\"" << content << "\"}\n";
    }
}