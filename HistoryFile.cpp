#include "HistoryFile.h"
#include <fstream>    // for ofstream and ifstream

// Constructor
HistoryFile::HistoryFile(const std::string& name)
{
    fileName = name;
}

// Save one message at the end of the file
void HistoryFile::saveMessage(const Message& m) const
{
    std::ofstream file(fileName, std::ios::app);   // app = append

    if (file.is_open())
    {
        file << m.getSender() << "|" << m.getText() << std::endl;
        file.close();
    }
}

// Load all messages from the file
int HistoryFile::loadMessages(Message messages[], int maxCount) const
{
    std::ifstream file(fileName);
    int count = 0;
    std::string line;

    // Read one line at a time until the file ends or the array is full
    while (count < maxCount && std::getline(file, line))
    {
        std::size_t pos = line.find("|");    // position of the "|"

        if (pos != std::string::npos)        // npos means "not found"
        {
            std::string sender = line.substr(0, pos);    // before the "|"
            std::string text = line.substr(pos + 1);     // after the "|"

            messages[count].setSender(sender);
            messages[count].setText(text);
            count++;
        }
    }

    file.close();
    return count;
}

// Erase the file by opening it in normal mode (not append)
void HistoryFile::clearFile() const
{
    std::ofstream file(fileName);    // opening this way empties the file
    file.close();
}