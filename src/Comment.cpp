#include "Comment.h"

namespace social
{

    int Comment::next_id = 1;

    Comment::Comment(const std::string &text)
        : id(next_id++), text(text), date(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()))
    {
    }

    int Comment::get_id() const { return id; }
    const std::string &Comment::get_text() const { return text; }
    std::time_t Comment::get_date() const { return date; }

    std::string Comment::date_string() const
    {
        char buf[64];
        std::tm tm = *std::localtime(&date);
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    void Comment::print() const
    {
        std::cout << "Comment{id=" << id << ", text=\"" << text << "\", date=" << date_string() << "}\n";
    }

}
