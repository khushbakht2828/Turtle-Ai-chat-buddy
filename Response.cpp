#include "Response.h"
#include <cstdlib>   // for rand()

// Default constructor
Response::Response()
{
    category = "General";
}

// Parameterized constructor
Response::Response(const std::string& categoryName)
{
    category = categoryName;
}

// Destructor (nothing special to clean up)
Response::~Response()
{
}

std::string Response::getCategory() const
{
    return category;
}

// General reply: picks one of three answers at random
std::string Response::getReply() const
{
    std::string replies[3] = {
        "Hello! I'm Turtly, your AI chat buddy. How can I help you today?",
        "Hi there! Ask me about studying, or ask for a joke or some motivation.",
        "Hey! Good to see you. What would you like to talk about?"
    };

    int index = rand() % 3;    // random number: 0, 1 or 2
    return replies[index];
}