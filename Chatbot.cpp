#include "Chatbot.h"

// Constructor: sets up the objects it contains
Chatbot::Chatbot() : history("data/chat_history.txt")
{
}

// Turns every letter into lowercase
std::string Chatbot::toLowerCase(const std::string& text) const
{
    std::string result = text;

    for (int i = 0; i < result.length(); i++)
    {
        if (result[i] >= 'A' && result[i] <= 'Z')
        {
            result[i] = result[i] + 32;    // 'A' + 32 becomes 'a'
        }
    }

    return result;
}

// Checks if "word" appears inside "text"
bool Chatbot::contains(const std::string& text, const std::string& word) const
{
    return text.find(word) != std::string::npos;
}

// Chooses the right reply
std::string Chatbot::getReply(const std::string& userText)
{
    user.addMessageCount();

    std::string text = toLowerCase(userText);

    // A parent pointer that will point to the correct child
    Response* chosen = &generalResponse;

    if (contains(text, "joke") || contains(text, "funny"))
    {
        chosen = &jokeResponse;
    }
    else if (contains(text, "motivat") || contains(text, "sad") || contains(text, "tired"))
    {
        chosen = &motivationResponse;
    }
    else if (contains(text, "study") || contains(text, "exam") ||
             contains(text, "homework") || contains(text, "learn"))
    {
        chosen = &studyResponse;
    }
    else if (contains(text, "hello") || contains(text, "hi") || contains(text, "hey"))
    {
        chosen = &generalResponse;
    }
    else
    {
        return "I'm not sure about that yet. Try asking for a joke, study tips or some motivation.";
    }

    // Polymorphism: same call, different result depending on the child
    return chosen->getReply();
}

void Chatbot::saveMessage(const Message& m)
{
    history.saveMessage(m);
}

int Chatbot::loadHistory(Message messages[], int maxCount)
{
    return history.loadMessages(messages, maxCount);
}

void Chatbot::clearHistory()
{
    history.clearFile();
}

User& Chatbot::getUser()
{
    return user;
}