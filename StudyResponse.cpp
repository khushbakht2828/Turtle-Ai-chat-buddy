#include "StudyResponse.h"
#include <cstdlib>   // for rand()

// Constructor: first calls the parent constructor with "Study"
StudyResponse::StudyResponse() : Response("Study")
{
}

// Overrides the parent's getReply()
std::string StudyResponse::getReply() const
{
    std::string replies[5] = {
        "Study in short sessions of 25 minutes, then take a 5 minute break.",
        "Make a simple timetable and follow it every day.",
        "Practice past papers. They show you what questions to expect.",
        "Explain the topic out loud as if you are teaching a friend.",
        "Sleep well before exams. A rested brain remembers more."
    };

    int index = rand() % 5;    // random number from 0 to 4
    return replies[index];
}