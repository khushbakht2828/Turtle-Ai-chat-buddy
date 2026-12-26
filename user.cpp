#include "User.h"

// Default constructor
User::User()
{
    name = "You";
    messagesSent = 0;
}

// Parameterized constructor
User::User(const std::string& userName)
{
    name = userName;
    messagesSent = 0;
}

std::string User::getName() const
{
    return name;
}

int User::getMessagesSent() const
{
    return messagesSent;
}

void User::setName(const std::string& userName)
{
    name = userName;
}

void User::addMessageCount()
{
    messagesSent = messagesSent + 1;
}