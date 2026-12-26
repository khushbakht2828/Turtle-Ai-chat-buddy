#pragma once
#include <string>
#include "Message.h"

class HistoryFile
{
private:
    std::string fileName;    // e.g. "data/chat_history.txt"

public:
    // Constructor
    HistoryFile(const std::string& name);

    // Add one message to the end of the file
    void saveMessage(const Message& m) const;

    // Read messages from the file into an array.
    // Returns how many messages were loaded.
    int loadMessages(Message messages[], int maxCount) const;

    // Erase everything in the file
    void clearFile() const;
};