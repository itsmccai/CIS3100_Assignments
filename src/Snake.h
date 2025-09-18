#include <SFML/Graphics.hpp>
enum class Direction {
    None,
    Left,
    Right,
    Up,
    Down
};

//用于创建snake 内部存坐标
struct SnakeSegment {
    SnakeSegment(int x, int y) : position(x, y) {}
    sf::Vector2i position;
};



class Snake
{
public:
    Snake(int l_blockSize);
    ~Snake();

    //Helper functions
    void SetDirection(Direction l_dir); //设置方向

    Direction GetDirection();
    int GetSpeed();
    sf::Vector2i GetPosition();
    int GetLives();
    int GetScore();
    void IncreaseScore();

    bool HasLost();
    void Lose();
    void ToggleLost(); 

    void Extend(); //延长蛇的身体
    void Reset(); //重置蛇的位置和状态

    void Move(); //移动蛇
    void Tick(); //更新蛇的状态
    void Cut(int l_segments); //切断蛇的身体
    void Render(sf::RenderWindow& l_window); //渲染蛇

private:
    void CheckCollision(); //检查蛇是否碰撞

    std::vector<SnakeSegment> m_snakeBody; //蛇身体的坐标
    int m_size;  //size of the graphics
    Direction m_dir;
    int m_speed;  //蛇的速度
    int m_lives;
    int m_score;
    bool m_lost;
    sf::RectangleShape m_bodyRect; //蛇身体的形状 用于渲染

    sf::Clock m_stepClock; //用于控制移动的时间间隔
    float m_stepInterval; //时间间隔 1.0f / m_speed
};