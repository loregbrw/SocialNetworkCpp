#include <iostream>
#include <memory>
#include <iomanip>

#include "User.h"
#include "Group.h"
#include "Post.h"
#include "Comment.h"
#include "Message.h"
#include "Profile.h"

using namespace std;
using namespace social;

namespace color
{
    const string reset = "\033[0m";
    const string bold = "\033[1m";
    const string red = "\033[31m";
    const string green = "\033[32m";
    const string yellow = "\033[33m";
    const string blue = "\033[34m";
    const string magenta = "\033[35m";
    const string cyan = "\033[36m";
}

void action_header(const string &title)
{
    cout << "\n"
         << color::bold << color::cyan
         << ">>> " << title << color::reset << "\n";
}

void ok(const string &msg)
{
    cout << color::green << "[OK] " << color::reset << msg << "\n";
}

int main()
{
    cout << color::bold << color::yellow
         << "=== Social Network ===\n"
         << color::reset;

    action_header("1. Creating users");
    auto joao = make_shared<User>("Joao", "joao@mail.com", "1234");
    ok("User 'Joao' created.");
    joao->print_summary();

    auto bruno = make_shared<User>("Bruno", "bruno@mail.com", "abcd");
    ok("User 'Bruno' created.");
    bruno->print_summary();

    auto ana = make_shared<User>("Ana", "ana@mail.com", "senha");
    ok("User 'Ana' created.");
    ana->print_summary();

    action_header("2. Editing Joao's profile");

    if (joao->get_profile())
    {
        joao->get_profile()->edit_profile("Software Engineer", "img.png");
        ok("Profile updated.");
        joao->get_profile()->print();
    }
    else
    {
        cout << color::red << "[WARN] Null profile in user1\n"
             << color::reset;
    }

    action_header("3. Joao follows Bruno");
    joao->follow(bruno);
    ok("Joao now follows Bruno.");
    cout << "\n-- Joao summary --\n";
    joao->print_summary();
    cout << "\n-- Bruno summary --\n";
    bruno->print_summary();

    action_header("4. Joao creates a post");
    auto post = joao->create_post("My first post!");
    ok("Post created by Joao.");
    cout << "\n-- Post --\n";
    if (post)
        post->print();

    action_header("5. Bruno comments on Joao's post");
    if (post)
    {
        Comment *c = post->comment(*bruno, "Nice job, Joao!");
        ok("Comment added by Bruno.");
        if (c)
        {
            cout << "\n-- Comment --\n";
            c->print();
        }
        cout << "\n-- Updated post --\n";
        post->print();
        post->print_comments();
    }

    action_header("6. Ana likes Joao's post");
    if (post)
    {
        post->like(*ana);
        ok("Like added by Ana.");
        cout << "\n-- Updated post --\n";
        post->print();
    }

    action_header("7. Creating group 'GRUPO' and adding members");
    auto grupo = make_shared<Group>("GRUPO", "Group for sharing knowledge");
    ok("Group 'GRUPO' created.");
    grupo->add_member(joao);
    ok("Joao added to group.");
    cout << "\n-- Members --\n";
    grupo->print_members();

    grupo->add_member(bruno);
    ok("Bruno added to group.");
    cout << "\n-- Members --\n";
    grupo->print_members();

    action_header("8. Message exchange between Joao and Bruno");
    auto msg1 = joao->send_message(bruno, "Hi Bruno!");
    ok("Message sent from Joao to Bruno.");
    if (msg1)
    {
        cout << "\n-- Sent message --\n";
        msg1->print();
    }

    auto msg2 = bruno->send_message(joao, "Hey Joao.");
    ok("Reply sent from Bruno to Joao.");
    if (msg2)
    {
        cout << "\n-- Sent message --\n";
        msg2->print();
    }

    cout << "\n-- Joao's inbox --\n";
    joao->print_messages();
    cout << "\n-- Bruno's inbox --\n";
    bruno->print_messages();

    action_header("9. Final post summary per user");
    cout << "\n-- Joao's posts --\n";
    joao->print_posts();

    cout << "\n-- Bruno's posts --\n";
    bruno->print_posts();

    cout << "\n-- Ana's posts --\n";
    ana->print_posts();

    return 0;
}
