#pragma once
#include <string>
#include "User.h"
#include "Response.h"
#include "StudyResponse.h"
#include "JokeResponse.h"
#include "MotivationResponse.h"
#include "HistoryFile.h"
#include "Message.h"

class Chatbot
{
private:
    // Composition: Chatbot HAS these objects
    User user;
    HistoryFile history;
    Response generalResponse;
    StudyResponse studyResponse;
    JokeResponse jokeResponse;
    MotivationResponse motivationResponse;

    // Helper functions (only used inside this class)
    std::string toLowerCase(const std::string& text) const;
    bool contains(const std::string& text, const std::string& word) const;

public:
    // Constructor
    Chatbot();

    // Gives the reply for the user's text
    std::string getReply(const std::string& userText);

    // Save one message to the file
    void saveMessage(const Message& m);

    // Load old messages from the file
    int loadHistory(Message messages[], int maxCount);

    // Erase the saved history
    void clearHistory();

    // Getter for the user
    User& getUser();
};