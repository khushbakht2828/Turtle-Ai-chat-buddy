#pragma once
#include <string>

class Message
{
private:
    std::string sender;   // "You" or "Turtly"
    std::string text;     // the message itself

public:
    // Constructors
    Message();                                              // default constructor
    Message(const std::string& senderName, const std::string& messageText);

    // Getters (read the private data)
    std::string getSender() const;
    std::string getText() const;

    // Setters (change the private data)
    void setSender(const std::string& senderName);
    void setText(const std::string& messageText);

    // Show the message in the console (useful for testing)
    void display() const;
};