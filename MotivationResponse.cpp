#include "MotivationResponse.h"
#include <cstdlib>   // for rand()

// Constructor: first calls the parent constructor with "Motivation"
MotivationResponse::MotivationResponse() : Response("Motivation")
{
}

// Overrides the parent's getReply()
std::string MotivationResponse::getReply() const
{
    std::string replies[5] = {
        "Small steps every day lead to big results. Keep going.",
        "You don't need to be perfect. You just need to start.",
        "Hard work beats talent when talent doesn't work hard.",
        "Every expert was once a beginner. Be patient with yourself.",
        "Your future self will thank you for the effort you make today."
    };

    int index = rand() % 5;    // random number from 0 to 4
    return replies[index];
}