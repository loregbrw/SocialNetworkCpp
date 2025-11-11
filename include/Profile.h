#pragma once
#include <string>
#include <ctime>

namespace social
{
    class Profile
    {
    private:
        std::string bio;
        std::string photo;
        std::time_t creation_date;

    public:
        Profile(const std::string &bio = "", const std::string &photo = "");
        const std::string &get_bio() const;
        const std::string &get_photo() const;
        std::time_t get_creation_date() const;
        std::string creation_date_string() const;

        void edit_profile(const std::string &bio, const std::string &photo);

        void print() const;
    };
}