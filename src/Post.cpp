#include "Post.h"
#include "Comment.h"
#include "User.h"
#include <iomanip>

namespace social
{
    int Post::next_id = 1;

    Post::Post(const std::string &content)
        : id(next_id++), content(content), publish_date(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()))
    {
    }

    int Post::get_id() const { return id; }
    const std::string &Post::get_content() const { return content; }
    std::time_t Post::get_publish_date() const { return publish_date; }

    std::string Post::date_string() const
    {
        char buf[64];
        std::tm tm = *std::localtime(&publish_date);
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    void Post::like(const User &user)
    {
        likes.insert(user.get_id());
    }

    Comment *Post::comment(const User &user, const std::string &text)
    {
        auto c = std::make_unique<Comment>(text);
        Comment *ptr = c.get();
        comments.push_back(std::move(c));
        return ptr;
    }

    void Post::print() const
    {
        std::cout << "Post{id=" << id << ", content=\"" << content << "\", publishDate=" << date_string()
                  << ", likes=" << likes.size() << ", comments=" << comments.size() << "}\n";
    }

    void Post::print_comments() const
    {
        for (const auto &c : comments)
            c->print();
    }

}