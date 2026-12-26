#include "Message.h"
#include <iostream>

// Default constructor: makes an empty message
Message::Message()
{
    sender = "";
    text = "";
}

// Parameterized constructor: makes a message with values
Message::Message(const std::string& senderName, const std::string& messageText)
{
    sender = senderName;
    text = messageText;
}

std::string Message::getSender() const
{
    return sender;
}

std::string Message::getText() const
{
    return text;
}

void Message::setSender(const std::string& senderName)
{
    sender = senderName;
}

void Message::setText(const std::string& messageText)
{
    text = messageText;
}

void Message::display() const
{
    std::cout << sender << ": " << text << std::endl;
}