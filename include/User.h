#pragma once
#include <string>
#include <vector>
#include <memory>
#include <set>
#include <iostream>
#include "Profile.h"

namespace social
{
    class Post;
    class Group;
    class Message;

    class User : public std::enable_shared_from_this<User>
    {
    private:
        int id;
        std::string name;
        std::string email;
        std::string password;

        static int next_id;

        std::unique_ptr<Profile> profile;

        std::vector<std::shared_ptr<Post>> posts;

        std::vector<std::weak_ptr<Group>> groups;

        std::set<int> following_ids;

        std::vector<std::shared_ptr<Message>> sent_messages;
        std::vector<std::shared_ptr<Message>> received_messages;

    public:
        User(const std::string &name, const std::string &email, const std::string &password);

        int get_id() const;
        const std::string &get_name() const;

        std::shared_ptr<Post> create_post(const std::string &content);

        void follow(const std::shared_ptr<User> &other);

        std::shared_ptr<Message> send_message(const std::shared_ptr<User> &receiver, const std::string &text);

        Profile *get_profile();
        void set_profile(std::unique_ptr<Profile> p);

        void join_group(const std::shared_ptr<Group> &group);

        void print_summary() const;
        void print_posts() const;
        void print_messages() const;
    };
}