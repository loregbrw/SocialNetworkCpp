#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>

namespace social
{
    class User;

    class Group
    {
    private:
        int id;
        std::string name;
        std::string description;

        static int next_id;

        std::vector<std::weak_ptr<User>> members;

    public:
        Group(const std::string &name, const std::string &description = "");
        int get_id() const;
        const std::string &get_name() const;
        const std::string &get_description() const;

        void add_member(const std::shared_ptr<User> &user);

        void print_members() const;
        void print() const;
    };
}