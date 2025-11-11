#include "User.h"
#include "Post.h"
#include "Message.h"
#include "Group.h"
#include <iostream>

namespace social
{
    int User::next_id = 1;

    User::User(const std::string &name, const std::string &email, const std::string &password)
        : id(next_id++), name(name), email(email), password(password), profile(std::make_unique<Profile>())
    {
    }

    int User::get_id() const { return id; }
    const std::string &User::get_name() const { return name; }

    std::shared_ptr<Post> User::create_post(const std::string &content)
    {
        auto p = std::make_shared<Post>(content);
        posts.push_back(p);
        return p;
    }

    void User::follow(const std::shared_ptr<User> &other)
    {
        if (!other)
            return;
        if (other->get_id() == id)
            return;
        following_ids.insert(other->get_id());
    }

    std::shared_ptr<Message> User::send_message(const std::shared_ptr<User> &receiver, const std::string &text)
    {
        if (!receiver)
            return nullptr;
        auto msg = std::make_shared<Message>(id, receiver->get_id(), text);
        sent_messages.push_back(msg);
        receiver->received_messages.push_back(msg);
        return msg;
    }

    Profile *User::get_profile() { return profile.get(); }
    void User::set_profile(std::unique_ptr<Profile> p) { profile = std::move(p); }

    void User::join_group(const std::shared_ptr<Group> &group)
    {
        if (!group)
            return;
        group->add_member(shared_from_this());
        groups.push_back(group);
    }

    void User::print_summary() const
    {
        std::cout << "User{id=" << id << ", name=\"" << name << "\", email=\"" << email << "\"}\n";
        if (profile)
            profile->print();
        std::cout << "Posts: " << posts.size() << ", Following: " << following_ids.size() << ", Groups: " << groups.size() << "\n";
    }

    void User::print_posts() const
    {
        std::cout << "Posts by " << name << ":\n";
        for (const auto &p : posts)
            p->print();
    }

    void User::print_messages() const
    {
        std::cout << "Messages sent by " << name << ":\n";
        for (const auto &m : sent_messages)
            m->print();
        std::cout << "Messages received by " << name << ":\n";
        for (const auto &m : received_messages)
            m->print();
    }

}