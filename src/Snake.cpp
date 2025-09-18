#include "Snake.h"

Snake::Snake(int l_blockSize)
{
    m_size = l_blockSize;
    m_bodyRect.setSize(sf::Vector2f(m_size - 1, m_size - 1));  //减掉一个像素 看起来使蛇分离
    Reset();
}
Snake::~Snake(){}

//每次新游戏开始前调用
void Snake::Reset()
{
    //初始状态：蛇的身体有3节
    m_snakeBody.clear();
    m_snakeBody.push_back(SnakeSegment(5, 7));
    m_snakeBody.push_back(SnakeSegment(5, 6));
    m_snakeBody.push_back(SnakeSegment(5, 5));

    m_dir = Direction::None;  //初始状态方向为无
    m_speed = 10;
    m_lives = 3;
    m_score = 0;
    m_lost = false;
}

//接受键盘输入 设置蛇的方向
void Snake::SetDirection(Direction l_dir)
{
    m_dir = l_dir;
}
//获取蛇的方向
Direction Snake::GetDirection()
{
    return m_dir;
}
//获取蛇的速度
int Snake::GetSpeed()
{
    return m_speed;
}
//获取蛇头的位置
sf::Vector2i Snake::GetPosition()
{
    if(!m_snakeBody.empty())
    {
        return m_snakeBody.front().position; //返回蛇头的位置
    }

    return sf::Vector2i(1,1);
}

int Snake::GetLives(){return m_lives;} //获取蛇的生命值
int Snake::GetScore(){return m_score;} //获取得分

void Snake::IncreaseScore(){m_score++;} //增加得分
bool Snake::HasLost(){return m_lost;} //检查是否失败
void Snake::Lose(){m_lost == true;} //失败
void Snake::ToggleLost(){m_lost = !m_lost;} //调试状态下：切换失败状态

void Snake::Extend()
{
    if(m_snakeBody.empty()){return;}

    SnakeSegment& tail_head = m_snakeBody[m_snakeBody.size() - 1]; //获取蛇头

    //因为只看蛇头和蛇头前一节的位置关系 所以没有考虑蛇转弯的情况
    if(m_snakeBody.size() > 1)
    {
        SnakeSegment& tail_bone = m_snakeBody[m_snakeBody.size() - 2]; //获取蛇尾前一节
        //根据蛇尾和蛇尾前一节的位置关系，决定新加的蛇节位置
        if(tail_head.position.x == tail_bone.position.x) //垂直方向
        {
            if(tail_head.position.y > tail_bone.position.y) //向下移动
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y + 1));
            }
            else //向上移动
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y - 1));
            }
        }
        else if(tail_head.position.y == tail_bone.position.y) //水平方向
        {
            if(tail_head.position.x > tail_bone.position.x) //向右移动
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x + 1, tail_head.position.y));
            }
            else //向左移动
            {
                m_snakeBody.push_back(SnakeSegment(tail_head.position.x - 1, tail_head.position.y));
            }
        }
    }
    else //蛇身体只有一节时
    {
        //根据当前方向决定新加的蛇节位置
        if(m_dir == Direction::Up)
        {
            m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y + 1));
        }
        else if(m_dir == Direction::Down)
        {
            m_snakeBody.push_back(SnakeSegment(tail_head.position.x, tail_head.position.y - 1));
        }
        else if(m_dir == Direction::Left)
        {
            m_snakeBody.push_back(SnakeSegment(tail_head.position.x + 1, tail_head.position.y));
        }
        else if(m_dir == Direction::Right)
        {
            m_snakeBody.push_back(SnakeSegment(tail_head.position.x - 1, tail_head.position.y));
        }
    }
        

}

void Snake::Tick()
{
    if(m_dir == Direction::None || m_lost){return;} //没有方向或者失败了就不动

    Move();
    CheckCollision();  
}

void Snake::Move()
{
    for(int i = m_snakeBody.size() - 1; i > 0; --i)
    {
        m_snakeBody[i].position = m_snakeBody[i - 1].position; //每节身体都移动到前一节的位置
    }
    if(m_dir == Direction::Up)
    {
        m_snakeBody[0].position.y -= 1; //蛇头向上移动
    }
    else if(m_dir == Direction::Down)
    {
        m_snakeBody[0].position.y += 1; //蛇头向下移动
    }
    else if(m_dir == Direction::Left)
    {
        m_snakeBody[0].position.x -= 1; //蛇头向左移动
    }
    else if(m_dir == Direction::Right)
    {
        m_snakeBody[0].position.x += 1; //蛇头向右移动
    }
}

void Snake::CheckCollision ()
{
    if(m_snakeBody.size() < 5){return;} //身体太短不检查碰撞
    SnakeSegment& head = m_snakeBody[0];
    for(auto itr = m_snakeBody.begin() + 1; itr != m_snakeBody.end(); ++itr)
    {
        if(itr->position == head.position) //蛇头和身体某节位置相同
        {
            int segments = m_snakeBody.end() - itr; //计算从碰撞点到蛇尾的节数
            Cut(segments); //切断蛇的身体
            break;
        }
    }
}
void Snake::Cut(int l_segments)
{
   for(int i = 0; i < l_segments; ++i)
   {
       if(m_snakeBody.size() > 3) //确保蛇身体至少有3节
       {
           m_snakeBody.pop_back(); //移除蛇尾
       }
       --m_lives; //减少生命值
       if(!m_lives)
       {
        Lose();
        return;
       }
   }
}

void Snake::Render(sf::RenderWindow& l_window)
{
    if(m_snakeBody.empty()){return;}

    auto head = m_snakeBody.begin();
    m_bodyRect.setFillColor(sf::Color::Red); //蛇头颜色
    m_bodyRect.setPosition(head->position.x * m_size, head->position.y *m_size); //设置位置
    l_window.draw(m_bodyRect); //绘制蛇头

    m_bodyRect.setFillColor(sf::Color::Green); //蛇身体颜色
    for(auto itr = m_snakeBody.begin() + 1; itr != m_snakeBody.end(); ++itr)
    {
        m_bodyRect.setPosition(itr->position.x * m_size, itr->position.y *m_size); //设置位置
        l_window.draw(m_bodyRect); //绘制蛇身体
    }   
}









