#pragma once
#include <string>

class User
{
private:
    std::string name;        // the user's name
    int messagesSent;        // how many messages the user has sent

public:
    // Constructors
    User();                                   // default: name is "You"
    User(const std::string& userName);        // custom name

    // Getters
    std::string getName() const;
    int getMessagesSent() const;

    // Setter
    void setName(const std::string& userName);

    // Call this each time the user sends a message
    void addMessageCount();
};