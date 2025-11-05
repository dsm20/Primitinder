#include "user.h"
#include <algorithm>
#include <sstream>

//Contructor
User::User(const std::string& name, int age, const std::string& gender, const std::string& phoneNumber,
           const std::string& profession, const std::string& school, double latitude, double longitude,
           bool isPremium, int minAgePref, int maxAgePref, int maxDistance, const std::string& interestedGender,
           const std::string& likedUsersStr)
    : name(name), age(age), gender(gender), phoneNumber(phoneNumber), profession(profession),
      school(school), latitude(latitude), longitude(longitude), premium(isPremium),
      minAgePreference(minAgePref), maxAgePreference(maxAgePref),
      maxDistancePreference(maxDistance), interestedGender(interestedGender), likedUsersStr(likedUsersStr) {
    // Initialize likedUsers from likedUsersStr
    std::istringstream iss(likedUsersStr);
    std::string likedUser;
    while (std::getline(iss, likedUser, '_')) {
        likedUsers.push_back(likedUser);
    }
}

// Getter methods
std::string User::getName() const {
    return name;
}

int User::getAge() const {
    return age;
}

std::string User::getGender() const {
    return gender;
}

std::string User::getPhoneNumber() const {
    return phoneNumber;
}

std::string User::getProfession() const {
    return profession;
}

std::string User::getSchool() const {
    return school;
}

double User::getLatitude() const {
    return latitude;
}

double User::getLongitude() const {
    return longitude;
}

bool User::isPremium() const {
    return premium;
}

int User::getMinAgePreference() const {
    return minAgePreference;
}

int User::getMaxAgePreference() const {
    return maxAgePreference;
}

int User::getMaxDistancePreference() const {
    return maxDistancePreference;
}

std::string User::getInterestedGender() const {
    return interestedGender;
}

std::vector<std::string> User::getLikedUsers() const {
    return likedUsers;
}


// Setter methods for fields like profession and school
void User::setProfession(const std::string& profession) {
    this->profession = profession;
}

void User::setSchool(const std::string& school) {
    this->school = school;
}

// Method to add a liked user
void User::addLikedUser(const std::string& phoneNumber) {
    likedUsers.push_back(phoneNumber);
}

// Method to remove a liked user
void User::removeLikedUser(const std::string& phoneNumber) {
    // Find the phoneNumber in likedUsers and remove it
    std::vector<std::string>::iterator it = std::find(likedUsers.begin(), likedUsers.end(), phoneNumber);
    if (it != likedUsers.end()) {
        likedUsers.erase(it);
    }
}
