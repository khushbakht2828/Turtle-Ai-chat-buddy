#include "ChatWindow.h"
#include <iostream>
#include <sstream>

// Colors used everywhere (neon green and teal on dark charcoal)
const sf::Color NEON_GREEN(0, 255, 140);
const sf::Color TEAL(0, 200, 200);
const sf::Color BACKGROUND(16, 18, 22);
const sf::Color PANEL(11, 13, 16);
const sf::Color BOX(26, 30, 36);
const sf::Color GREY(140, 150, 155);
const sf::Color RED(255, 90, 90);

// Constructor: creates the window, loads the font and the old chat
ChatWindow::ChatWindow() : window(sf::VideoMode({1000, 650}), "Turtly - Your AI Chat Buddy")
{
    window.setFramerateLimit(60);

    fontLoaded = font.openFromFile("assets/font.ttf");
    if (!fontLoaded)
    {
        std::cout << "Could not load assets/font.ttf" << std::endl;
    }

    // Load saved messages from the file
    messageCount = bot.loadHistory(messages, MAX_MESSAGES);

    if (messageCount == 0)
    {
        showWelcome();
    }
}

// ---------- Drawing helpers ----------

void ChatWindow::drawText(const std::string& str, float x, float y,
                          unsigned int size, sf::Color color)
{
    sf::Text text(font, str, size);
    text.setFillColor(color);
    text.setPosition({x, y});
    window.draw(text);
}

void ChatWindow::drawBox(float x, float y, float w, float h,
                         sf::Color fill, sf::Color outline, float thickness)
{
    sf::RectangleShape box({w, h});
    box.setPosition({x, y});
    box.setFillColor(fill);
    box.setOutlineColor(outline);
    box.setOutlineThickness(thickness);
    window.draw(box);
}

void ChatWindow::drawLogo(float x, float y)
{
    // Four legs
    sf::CircleShape leg(5.f);
    leg.setFillColor(TEAL);
    leg.setPosition({x + 3, y - 1});
    window.draw(leg);
    leg.setPosition({x + 27, y - 1});
    window.draw(leg);
    leg.setPosition({x + 3, y + 31});
    window.draw(leg);
    leg.setPosition({x + 27, y + 31});
    window.draw(leg);

    // Head
    sf::CircleShape head(6.f);
    head.setFillColor(NEON_GREEN);
    head.setPosition({x + 36, y + 12});
    window.draw(head);

    // Shell: a circle with 6 points is a hexagon
    sf::CircleShape shell(18.f, 6);
    shell.setFillColor(sf::Color(18, 24, 28));
    shell.setOutlineColor(NEON_GREEN);
    shell.setOutlineThickness(2.f);
    shell.setPosition({x + 2, y});
    window.draw(shell);

    // Small hexagon in the middle of the shell
    sf::CircleShape pattern(8.f, 6);
    pattern.setFillColor(sf::Color::Transparent);
    pattern.setOutlineColor(TEAL);
    pattern.setOutlineThickness(1.5f);
    pattern.setPosition({x + 12, y + 10});
    window.draw(pattern);
}

// ---------- Chat helpers ----------

// Splits long text into lines so it fits inside a bubble
std::string ChatWindow::wrapText(const std::string& text, int maxChars)
{
    std::istringstream words(text);    // lets us read the text word by word
    std::string word;
    std::string result = "";
    int lineLength = 0;

    while (words >> word)
    {
        int wordLength = static_cast<int>(word.length());

        if (lineLength > 0 && lineLength + 1 + wordLength > maxChars)
        {
            result += "\n";            // start a new line
            lineLength = 0;
        }
        else if (lineLength > 0)
        {
            result += " ";
            lineLength++;
        }

        result += word;
        lineLength += wordLength;
    }

    return result;
}

// Adds a message to the list shown on screen
void ChatWindow::addToScreen(const Message& m)
{
    if (messageCount >= MAX_MESSAGES)
    {
        // The list is full: move everything up by one to make space
        for (int i = 0; i < MAX_MESSAGES - 1; i++)
        {
            messages[i] = messages[i + 1];
        }
        messageCount = MAX_MESSAGES - 1;
    }

    messages[messageCount] = m;
    messageCount++;
}

// A greeting shown on an empty chat (not saved to the file)
void ChatWindow::showWelcome()
{
    Message welcome("Turtly", "Hello! I'm Turtly, your AI chat buddy. Ask me for study tips, a joke or some motivation.");
    addToScreen(welcome);
}

// Sends what the user typed and shows Turtly's reply
void ChatWindow::sendMessage()
{
    if (inputText.empty())
    {
        return;
    }

    // 1. The user's message
    Message userMsg("You", inputText);
    addToScreen(userMsg);
    bot.saveMessage(userMsg);

    // 2. The chatbot decides the reply
    std::string reply = bot.getReply(inputText);

    // 3. Turtly's message
    Message botMsg("Turtly", reply);
    addToScreen(botMsg);
    bot.saveMessage(botMsg);

    inputText = "";
}

// Clear Chat: erases the screen AND the saved file
void ChatWindow::clearChat()
{
    bot.clearHistory();
    messageCount = 0;
    showWelcome();
}

// New Chat: fresh screen, but the saved file is kept
void ChatWindow::newChat()
{
    messageCount = 0;
    showWelcome();
}

// Is the point p inside the rectangle?
bool ChatWindow::isInside(sf::Vector2i p, float x, float y, float w, float h)
{
    return p.x >= x && p.x <= x + w && p.y >= y && p.y <= y + h;
}

// Checks which button was clicked
void ChatWindow::handleClick(sf::Vector2i p)
{
    if (isInside(p, 900, 570, 70, 50))         // Send
    {
        sendMessage();
    }
    else if (isInside(p, 20, 100, 220, 42))    // New Chat
    {
        newChat();
    }
    else if (isInside(p, 20, 540, 220, 38))    // Clear Chat
    {
        clearChat();
    }
    else if (isInside(p, 20, 590, 220, 38))    // Exit
    {
        window.close();
    }
}

// ---------- Parts of the screen ----------

void ChatWindow::drawSidebar()
{
    drawBox(0, 0, 260, 650, PANEL, PANEL, 0);
    drawBox(259, 0, 1, 650, TEAL, TEAL, 0);

    drawLogo(20, 24);
    drawText("TURTLY", 80, 20, 26, NEON_GREEN);
    drawText("AI Chat Buddy", 80, 52, 13, GREY);

    // New Chat button
    drawBox(20, 100, 220, 42, BOX, NEON_GREEN, 1);
    drawText("+   New Chat", 62, 108, 18, NEON_GREEN);

    // Chat history: your last 4 messages, newest first
    drawText("CHAT HISTORY", 20, 170, 13, GREY);

    int shown = 0;
    float y = 198;
    for (int i = messageCount - 1; i >= 0 && shown < 4; i--)
    {
        if (messages[i].getSender() == "You")
        {
            std::string t = messages[i].getText();
            if (t.length() > 22)
            {
                t = t.substr(0, 20) + "...";
            }

            drawBox(20, y, 220, 36, BOX, BOX, 0);
            drawText(t, 32, y + 6, 16, sf::Color::White);
            y += 44;
            shown++;
        }
    }

    if (shown == 0)
    {
        drawText("No messages yet", 20, 202, 14, GREY);
    }

    // How many messages the user has sent (comes from the User class)
    std::string countText = "Messages sent: " + std::to_string(bot.getUser().getMessagesSent());
    drawText(countText, 20, 505, 13, GREY);

    // Bottom buttons
    drawBox(20, 540, 220, 38, BOX, TEAL, 1);
    drawText("Clear Chat", 82, 546, 16, TEAL);
    drawBox(20, 590, 220, 38, BOX, RED, 1);
    drawText("Exit", 117, 596, 16, RED);
}

void ChatWindow::drawHeader()
{
    drawBox(260, 0, 740, 70, PANEL, PANEL, 0);
    drawBox(260, 69, 740, 1, sf::Color(40, 46, 52), sf::Color(40, 46, 52), 0);

    drawText("Turtly", 290, 14, 24, sf::Color::White);

    sf::CircleShape glow(8.f);
    glow.setFillColor(sf::Color(0, 255, 140, 50));
    glow.setPosition({292, 47});
    window.draw(glow);

    sf::CircleShape dot(4.f);
    dot.setFillColor(NEON_GREEN);
    dot.setPosition({296, 51});
    window.draw(dot);

    drawText("Online", 312, 45, 13, GREY);
}

// Draws the chat bubbles, starting from the newest at the bottom
void ChatWindow::drawMessages()
{
    float bottom = 550;    // where the newest bubble ends

    for (int i = messageCount - 1; i >= 0; i--)
    {
        bool isUser = (messages[i].getSender() == "You");

        // Wrap the text and work out the bubble size
        std::string wrapped = wrapText(messages[i].getText(), 44);

        int lines = 1;
        for (int c = 0; c < static_cast<int>(wrapped.length()); c++)
        {
            if (wrapped[c] == '\n')
            {
                lines++;
            }
        }

        sf::Text measure(font, wrapped, 17);
        float textWidth = measure.getLocalBounds().size.x;
        if (textWidth < 60)
        {
            textWidth = 60;
        }

        float w = textWidth + 32;
        float h = 26 + lines * 23 + 14;
        float y = bottom - h;

        if (y < 80)
        {
            break;    // no more space at the top, older messages stay hidden
        }

        // User bubbles go on the right, Turtly bubbles on the left
        float x;
        sf::Color fillColor;
        sf::Color lineColor;
        if (isUser)
        {
            x = 970 - w;
            fillColor = sf::Color(0, 60, 50);
            lineColor = NEON_GREEN;
        }
        else
        {
            x = 290;
            fillColor = BOX;
            lineColor = TEAL;
        }

        // Soft glow, then the bubble, then the text
        drawBox(x - 2, y - 2, w + 4, h + 4, sf::Color::Transparent,
                sf::Color(lineColor.r, lineColor.g, lineColor.b, 40), 3);
        drawBox(x, y, w, h, fillColor, lineColor, 1);

        drawText(messages[i].getSender(), x + 16, y + 6, 12, lineColor);
        drawText(wrapped, x + 16, y + 24, 17, sf::Color::White);

        bottom = y - 16;    // the next bubble goes above this one
    }
}

void ChatWindow::drawInputBar()
{
    // Glow, then the bar
    drawBox(287, 567, 606, 56, sf::Color::Transparent, sf::Color(0, 255, 140, 40), 3);
    drawBox(290, 570, 600, 50, BOX, TEAL, 1);

    if (inputText.empty())
    {
        drawText("Type a message...", 305, 581, 18, GREY);
    }
    else
    {
        drawText(inputText, 305, 581, 18, sf::Color::White);
    }

    // Blinking cursor
    int blink = static_cast<int>(clock.getElapsedTime().asSeconds() * 2);
    if (blink % 2 == 0 && !inputText.empty())
    {
        sf::Text measure(font, inputText, 18);
        float cursorX = 305 + measure.getLocalBounds().size.x + 3;
        drawBox(cursorX, 581, 2, 24, NEON_GREEN, NEON_GREEN, 0);
    }

    // Send button
    drawBox(900, 570, 70, 50, NEON_GREEN, NEON_GREEN, 0);
    drawText("Send", 914, 581, 18, sf::Color(10, 14, 12));
}

// ---------- Main loop ----------

void ChatWindow::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        // Mouse click
        if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouse->button == sf::Mouse::Button::Left)
            {
                handleClick(mouse->position);
            }
        }

        // Typing
        if (const auto* textEvent = event->getIf<sf::Event::TextEntered>())
        {
            unsigned int code = textEvent->unicode;

            if (code == 13)    // Enter key
            {
                sendMessage();
            }
            else if (code == 8)    // Backspace
            {
                if (!inputText.empty())
                {
                    inputText.pop_back();
                }
            }
            else if (code >= 32 && code < 127)
            {
                if (inputText.length() < 55)
                {
                    inputText += static_cast<char>(code);
                }
            }
        }
    }
}

void ChatWindow::draw()
{
    window.clear(BACKGROUND);

    drawSidebar();
    drawHeader();
    drawMessages();
    drawInputBar();

    window.display();
}

void ChatWindow::run()
{
    if (!fontLoaded)
    {
        return;
    }

    while (window.isOpen())
    {
        handleEvents();
        draw();
    }
}