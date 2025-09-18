#include "World.h"

World::World(sf::Vector2u l_windSize)
{
    m_blockSize = 16; //每块的大小 16x16像素
   
    m_worldSize =l_windSize;
    RespawnApple();
    m_apple.setRadius(m_blockSize / 2); //苹果的半径
    m_apple.setFillColor(sf::Color::Red); //苹果的颜色

    for(int i = 0; i < 4; ++i)
    {   
        m_bounds[i].setFillColor(sf::Color::White); //边界颜色
        if(!((i+1)%2))
        {
            m_bounds[i].setSize(sf::Vector2f(m_worldSize.x, m_blockSize)); //上边界和下边界
        }
        else
        {
            m_bounds[i].setSize(sf::Vector2f(m_blockSize, m_worldSize.y)); //左边界和右边界
        }
        if(i < 2)
        {
            m_bounds[i].setPosition(0,0); //上边界和左边界位置
        }
        else
        {
            m_bounds[i].setOrigin(m_bounds[i].getSize()); //设置原点为边界的右下角
            m_bounds[i].setPosition(m_worldSize.x, m_worldSize.y); //下边界和右边界位置
        }
    }
    
}
World::~World(){}

void World::RespawnApple()
{
    int maxX = (m_worldSize.x / m_blockSize) - 2; //减去边界
    int maxY = (m_worldSize.y / m_blockSize) - 2; //减去边界

    m_item.x = (std::rand() % maxX) + 1; //确保苹果不在边界上
    m_item.y = (std::rand() % maxY) + 1;

    m_apple.setPosition(m_item.x * m_blockSize, m_item.y * m_blockSize); //设置苹果的位置
}

void World::Update(Snake& l_player)
{
   if(l_player.GetPosition() == m_item) //蛇头位置和苹果位置相同
   {
       l_player.Extend(); //延长蛇的身体
       l_player.IncreaseScore(); //增加得分
       RespawnApple(); //重新生成苹果
   }

   int gridSizeX = m_worldSize.x / m_blockSize;
   int gridSizeY = m_worldSize.y / m_blockSize;

   if(l_player.GetPosition().x <= 0 ||
      l_player.GetPosition().y <= 0 ||
      l_player.GetPosition().x >= gridSizeX - 1 || l_player.GetPosition().y >= gridSizeY - 1)
      {
        l_player.Lose(); //蛇碰到边界 失败
      }
}

void World::Render(sf::RenderWindow& l_window)
{
    for(int i = 0; i < 4; ++i)
    {
        l_window.draw(m_bounds[i]); //绘制边界
    }
        l_window.draw(m_apple); //绘制苹果

}

int World::GetBlockSize(){return m_blockSize;} //获取每块的大小