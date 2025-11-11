#include "Group.h"
#include "User.h"
#include <algorithm>

namespace social
{
    int Group::next_id = 1;

    Group::Group(const std::string &name, const std::string &description)
        : id(next_id++), name(name), description(description)
    {
    }

    int Group::get_id() const { return id; }
    const std::string &Group::get_name() const { return name; }
    const std::string &Group::get_description() const { return description; }

    void Group::add_member(const std::shared_ptr<User> &user)
    {
        for (const auto &w : members)
        {
            if (auto s = w.lock())
            {
                if (s->get_id() == user->get_id())
                    return;
            }
        }
        members.push_back(user);
    }

    void Group::print_members() const
    {
        std::cout << "Group \"" << name << "\" members:\n";
        for (const auto &w : members)
        {
            if (auto s = w.lock())
            {
                std::cout << "  - " << s->get_name() << " (id=" << s->get_id() << ")\n";
            }
        }
    }

    void Group::print() const
    {
        std::cout << "Group{id=" << id << ", name=\"" << name << "\", description=\"" << description << "\"}\n";
        print_members();
    }

}