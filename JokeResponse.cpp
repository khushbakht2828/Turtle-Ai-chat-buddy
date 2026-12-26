#include "JokeResponse.h"
#include <cstdlib>   // for rand()

// Constructor: first calls the parent constructor with "Joke"
JokeResponse::JokeResponse() : Response("Joke")
{
}

// Overrides the parent's getReply()
std::string JokeResponse::getReply() const
{
    std::string replies[5] = {
        "Why do programmers prefer dark mode? Because light attracts bugs.",
        "Why was the computer cold? It left its Windows open.",
        "I would tell you a UDP joke, but you might not get it.",
        "Why did the developer go broke? He used up all his cache.",
        "There are 10 types of people: those who understand binary and those who don't."
    };

    int index = rand() % 5;    // random number from 0 to 4
    return replies[index];
}