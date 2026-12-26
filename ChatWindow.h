#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Chatbot.h"
#include "Message.h"

class ChatWindow
{
private:
    static const int MAX_MESSAGES = 500;

    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;
    std::string inputText;     // what the user is typing
    sf::Clock clock;           // used to blink the cursor

    // Composition: ChatWindow HAS a Chatbot and a list of messages
    Chatbot bot;
    Message messages[MAX_MESSAGES];
    int messageCount;

    // Helper functions for drawing
    void drawText(const std::string& str, float x, float y,
                  unsigned int size, sf::Color color);
    void drawBox(float x, float y, float w, float h,
                 sf::Color fill, sf::Color outline, float thickness);
    void drawLogo(float x, float y);

    // Parts of the screen
    void drawSidebar();
    void drawHeader();
    void drawMessages();
    void drawInputBar();

    // Chat helpers
    std::string wrapText(const std::string& text, int maxChars);
    void addToScreen(const Message& m);
    void showWelcome();
    void sendMessage();
    void clearChat();
    void newChat();
    bool isInside(sf::Vector2i p, float x, float y, float w, float h);
    void handleClick(sf::Vector2i p);

    // Main steps of the loop
    void handleEvents();
    void draw();

public:
    ChatWindow();
    void run();
};