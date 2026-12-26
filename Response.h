#pragma once
#include <string>

class Response
{
protected:
    std::string category;    // e.g. "General", "Study", "Joke"

public:
    // Constructors
    Response();
    Response(const std::string& categoryName);

    // Virtual destructor (needed for base classes)
    virtual ~Response();

    // Getter
    std::string getCategory() const;

    // Virtual function: child classes will replace this with their own version
    virtual std::string getReply() const;
};