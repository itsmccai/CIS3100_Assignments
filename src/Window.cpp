#include "Window.h"

Window::Window()
{
    Setup("Window", sf::Vector2u(640, 480));
}

Window::Window(const std::string& l_title, const sf::Vector2u& l_size)
{
    Setup(l_title, l_size);
}

Window::~Window()
{
    Destroy();
}

//初始化并追踪传递给构造函数的窗口属性
void Window::Setup(const std::string& l_title, const sf::Vector2u& l_size)
{
    m_windowTitle = l_title;
    m_windowSize = l_size;
    m_isFullscreen = false;
    m_isDone = false;

    Create();
}
void Window::Create ()
{
    auto style = (m_isFullscreen) ? sf::Style::Fullscreen : sf::Style::Default;
    //用指定的 VideoMode、标题、窗口样式重新创建一个窗口
    //因为m_window是一个sf::RenderWindow对象
    m_window.create(sf::VideoMode(m_windowSize.x, m_windowSize.y, 32u),
                m_windowTitle, style);}

void Window::Destroy()
{
    m_window.close();
}

void Window::Update()
{
    sf::Event event;
    while(m_window.pollEvent(event))
    {
        if(event.type == sf::Event::Closed)
        {
            m_isDone = true; //关上窗口
        }
        else if(event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::F5)
                {
                    ToggleFullscreen(); //按F5切换全屏
                }
    }
}

void Window::ToggleFullscreen()
{
    m_isFullscreen = !m_isFullscreen; //切换布尔值
    Destroy(); //销毁当前窗口
    Create();  //创建一个新窗口 
}

bool Window::IsDone (){return m_isDone;}
bool Window::isFullscreen(){return m_isFullscreen;}
sf::Vector2u Window::GetWindowSize(){return m_windowSize;}

void Window::Draw(sf::Drawable& l_drawable)
{
    m_window.draw(l_drawable);
}



