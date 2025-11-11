#include "Profile.h"
#include <iostream>
#include <chrono>

namespace social
{

    Profile::Profile(const std::string &bio, const std::string &photo)
        : bio(bio), photo(photo), creation_date(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()))
    {
    }

    const std::string &Profile::get_bio() const { return bio; }
    const std::string &Profile::get_photo() const { return photo; }
    std::time_t Profile::get_creation_date() const { return creation_date; }

    std::string Profile::creation_date_string() const
    {
        char buf[64];
        std::tm tm = *std::localtime(&creation_date);
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    void Profile::edit_profile(const std::string &new_bio, const std::string &new_photo)
    {
        bio = new_bio;
        photo = new_photo;
    }

    void Profile::print() const
    {
        std::cout << "Profile{bio=\"" << bio << "\", photo=\"" << photo << "\", creationDate=" << creation_date_string() << "}\n";
    }

}