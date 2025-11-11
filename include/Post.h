#pragma once
#include <string>
#include <vector>
#include <memory>
#include <set>
#include <ctime>
#include <iostream>
#include "Comment.h"

namespace social
{
    class User;

    class Post
    {
    private:
        int id;
        std::string content;
        std::time_t publish_date;

        std::vector<std::unique_ptr<Comment>> comments;

        std::set<int> likes;

        static int next_id;

    public:
        Post(const std::string &content);
        int get_id() const;
        const std::string &get_content() const;
        std::time_t get_publish_date() const;
        std::string date_string() const;

        void like(const User &user);

        Comment *comment(const User &user, const std::string &text);

        void print() const;
        void print_comments() const;
    };
}