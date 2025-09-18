#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

struct MyRectangle 
{
    sf::RectangleShape shape;
    sf::Text text;
    sf::Vector2f velocity;
};

struct MyCircle 
{
    sf::CircleShape shape;
    sf::Text text;
    sf::Vector2f velocity;
};

int main()
{
    std::ifstream file("config.txt");
    if(!file.is_open())
    {
        std::cerr << "Failed to open config.txt\n";
        return 1;
    }

    // default settings
    int windowWidth = 800, windowHeight = 600;
    sf::Font font;
    bool isFontLoaded = false;
    int fontSize = 24;
    sf::Color fontColor = sf::Color::White;
    
    std::vector<MyRectangle> rectangles;
    std::vector<MyCircle> circles;

    std::string line;
    while(std::getline(file, line))
    {
        if (line.empty() || (line[0] == '/' && line[1] == '/')) continue;

        std::stringstream ss(line);
        std::string type;
        ss >> type;

        if (type == "Window") 
        {
            ss >> windowWidth >> windowHeight;
        } 
        else if (type == "Font") 
        {
            std::string fileName; 
            int r,g,b;
            ss >> fileName >> fontSize >> r >> g >> b;
            if (font.loadFromFile(fileName)) 
            {
                isFontLoaded = true;
                fontColor = sf::Color(r,g,b);
            } 
            else 
            {
                std::cerr << "Failed to load font.\n";
            }
        } 
        else if (type == "Rectangle") 
        {
            std::string RecName; 
            float PosX,PosY,SpeedX,SpeedY,Width,Height;
            int r,g,b;
            ss >> RecName >> PosX >> PosY >> SpeedX >> SpeedY >> r >> g >> b >> Width >> Height;

            MyRectangle mr;
            mr.shape = sf::RectangleShape(sf::Vector2f(Width,Height));
            mr.shape.setPosition(PosX, PosY);
            mr.shape.setFillColor(sf::Color(r,g,b));
            mr.velocity = sf::Vector2f(SpeedX, SpeedY);

            if (isFontLoaded) 
            {
                mr.text.setFont(font);
                mr.text.setString(RecName);
                mr.text.setCharacterSize(fontSize);
                mr.text.setFillColor(fontColor);
            }
            rectangles.push_back(mr);
        } 
        else if (type == "Circle") 
        {
            std::string CircleName; 
            float PosX,PosY,SpeedX,SpeedY,Radius;
            int r,g,b;
            ss >> CircleName >> PosX >> PosY >> SpeedX >> SpeedY >> r >> g >> b >> Radius;

            MyCircle mc;
            mc.shape = sf::CircleShape(Radius);
            mc.shape.setPosition(PosX, PosY);
            mc.shape.setFillColor(sf::Color(r,g,b));
            mc.velocity = sf::Vector2f(SpeedX, SpeedY);

            if (isFontLoaded) 
            {
                mc.text.setFont(font);
                mc.text.setString(CircleName);
                mc.text.setCharacterSize(fontSize);
                mc.text.setFillColor(fontColor);
            }
            circles.push_back(mc);
        }
    }
    file.close();


    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Game 01");

    while (window.isOpen()) 
    {
        sf::Event e;
        while (window.pollEvent(e)) 
        {
            if (e.type == sf::Event::Closed) window.close();
        }

        window.clear(sf::Color::White);

        // Rendering rectangles
        for (auto& mr : rectangles) 
        {
            sf::Vector2f pos = mr.shape.getPosition();
            sf::Vector2f size = mr.shape.getSize();
            pos += mr.velocity;

            // detect collision with window borders
            if (pos.x <= 0 && mr.velocity.x < 0)  //touch left border and the velocity is towards left
            {
                pos.x = 0;//make it exactly at the left border
                mr.velocity.x = -mr.velocity.x; //bounce back
            }
            if (pos.x + size.x >= windowWidth && mr.velocity.x > 0) //velocity is towards right
            {
                pos.x = windowWidth - size.x;
                mr.velocity.x = -mr.velocity.x;
            }
            if (pos.y <= 0 && mr.velocity.y < 0) 
            {
                pos.y = 0;
                mr.velocity.y = -mr.velocity.y;
            }
            if (pos.y + size.y >= windowHeight && mr.velocity.y > 0) 
            {
                pos.y = windowHeight - size.y;
                mr.velocity.y = -mr.velocity.y;
            }


            mr.shape.setPosition(pos);

             // get the coordinates of the center
            auto shapeBounds = mr.shape.getLocalBounds();
            auto textBounds  = mr.text.getLocalBounds();
            sf::Vector2f shapeCenter( pos.x + shapeBounds.width  / 2.f,pos.y + shapeBounds.height / 2.f);
            sf::Vector2f textCenter(  textBounds.left + textBounds.width  / 2.f,textBounds.top  + textBounds.height / 2.f);
            
            mr.text.setPosition(shapeCenter - textCenter);

            window.draw(mr.shape);
            window.draw(mr.text);
        }

        // rendering circles
        for (auto& mc : circles) 
        {
            sf::Vector2f pos = mc.shape.getPosition();
            float r = mc.shape.getRadius();
            pos += mc.velocity;

             if (pos.x <= 0 && mc.velocity.x < 0) 
            {
                pos.x = 0;
                mc.velocity.x = -mc.velocity.x;
            }
            if (pos.x + 2*r >= windowWidth && mc.velocity.x > 0)
            {
                pos.x = windowWidth - 2*r;
                mc.velocity.x = -mc.velocity.x;
            }
            if (pos.y <= 0 && mc.velocity.y < 0) {
                pos.y = 0;
                mc.velocity.y = -mc.velocity.y;
            }
            if (pos.y + 2*r >= windowHeight && mc.velocity.y > 0) 
            {
                pos.y = windowHeight - 2*r;
                mc.velocity.y = -mc.velocity.y;
            }

            mc.shape.setPosition(pos);
            // get the coordinates of the center
            auto shapeBounds = mc.shape.getLocalBounds();
            auto textBounds  = mc.text.getLocalBounds();
            sf::Vector2f shapeCenter( pos.x + shapeBounds.width  / 2.f,pos.y + shapeBounds.height / 2.f);
                                       
            sf::Vector2f textCenter(  textBounds.left + textBounds.width  / 2.f,textBounds.top  + textBounds.height / 2.f);
                                       
            
            mc.text.setPosition(shapeCenter - textCenter);


            window.draw(mc.shape);
            window.draw(mc.text);
        }

        window.display();
    }

    return 0;
}
