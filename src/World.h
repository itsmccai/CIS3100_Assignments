#include<SFML/Graphics.hpp>
#include"Snake.cpp"

class World
{
public:
    World(sf::Vector2u l_windSize);
    ~World();

    int GetBlockSize();

    void RespawnApple();

    void Update(Snake& l_player);
    void Render(sf::RenderWindow& l_window);

private:
    sf::Vector2u m_worldSize; //世界的大小 以块为单位
    sf::Vector2i m_item;
    int m_blockSize;

    sf::CircleShape m_apple; //苹果的形状
    sf::RectangleShape m_bounds[4]; //边界的形状


};