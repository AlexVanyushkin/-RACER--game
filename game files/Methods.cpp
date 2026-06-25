#include <windows.h>
#include <iostream>
#include "Classes.h"
#include <string>

#define KEY_ENTER ((GetAsyncKeyState(VK_RETURN) & 0x8000) ? 1 : 0)


using namespace std;           // Пространство имен std
extern HDC hdc;

#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)

//Location
Location::Location(int InitX, int InitY)
{
    X = InitX; Y = InitY;
}
Location::~Location() {}
int Location::GetX() { return X; }
int Location::GetY() { return Y; }
void Location::SetX(int NewX)
{
    X = NewX;
}
void Location::SetY(int NewY)
{
    Y = NewY;
}

//Point
Point::Point(int InitX, int InitY) :Location(InitX, InitY)
{
    Speed = 0;
    Visible = false;
    Id = 0;
}
Point::~Point() {}

//Road
Road::Road(int InitX, int InitY) :Point(InitX, InitY)
{
    Visible = false;
    Id = 5;//Id дрроги
}
Road::~Road(){}

//Car
Car::Car(int InitX, int InitY) :TransportVehicle(InitX, InitY)
{
    Visible = false;
    FrontWheelRaduis = 60;
    RearWheelRaduis = 60;
    Speed = 10;
    HP = 3;
    Id = 11;
}
Car::~Car() {}

//SportCar
SportCar::SportCar(int InitX, int InitY) :TransportVehicle(InitX, InitY)
{
    Visible = false;
    FrontWheelRaduis = 45;
    RearWheelRaduis = 50;
    Speed = 5;
    Id = 21;//целый спорткар
}
SportCar::~SportCar() {}

//FelonCar
FelonCar::FelonCar(int InitX, int InitY) :Car(InitX, InitY)
{
    Visible = false;
    Id = 31;//машина преступников
}
FelonCar::~FelonCar(){}

//FrontBrokenCar
FrontBrokenCar::FrontBrokenCar(int InitX, int InitY) :Car(InitX, InitY)
{
    Visible = false;
    Id = 12;
}
FrontBrokenCar::~FrontBrokenCar() {}

//RearBrokenCar
RearBrokenCar::RearBrokenCar(int InitX, int InitY) :Car(InitX, InitY)
{
    Visible = false;
    Id = 13;
}
RearBrokenCar::~RearBrokenCar() {}

//RoofBrokenCar
RoofBrokenCar::RoofBrokenCar(int InitX, int InitY) :Car(InitX, InitY)
{
    Visible = false;
    Id = 14;
}
RoofBrokenCar::~RoofBrokenCar() {}

//WheelBrokenCar
WheelBrokenCar::WheelBrokenCar(int InitX, int InitY) :Car(InitX, InitY)
{
    Visible = false;
    Id = 15;
}
WheelBrokenCar::~WheelBrokenCar() {}

//WheelFrontBrokenCar
WheelFrontBrokenCar::WheelFrontBrokenCar(int InitX, int InitY) :FrontBrokenCar(InitX, InitY)
{
    Visible = false;
    Id = 125;
}
WheelFrontBrokenCar::~WheelFrontBrokenCar() {}

//WheelRearBrokenCar
WheelRearBrokenCar::WheelRearBrokenCar(int InitX, int InitY) :RearBrokenCar(InitX, InitY)
{
    Visible = false;
    Id = 135;
}
WheelRearBrokenCar::~WheelRearBrokenCar() {}

//КОНТРОЛЬНОЕ ЗАДАНИЕ---------------------------------------------------------------------
//WheelRoofBrokenCar
WheelRoofBrokenCar::WheelRoofBrokenCar(int InitX, int InitY) : RoofBrokenCar(InitX, InitY)
{
    Visible = false;
    Id = 145;
}
WheelRoofBrokenCar::~WheelRoofBrokenCar() {}
//----------------------------------------------------------------------------------------

//Conflict-----------------------------------------------------
Conflict::Conflict(int InitX, int InitY) :Point(InitX, InitY){}
//-------------------------------------------------------------

//TransportVehicle---------------------------------------------
TransportVehicle::TransportVehicle(int InitX, int InitY) :Point(InitX, InitY){}
//-------------------------------------------------------------

//Stone
Stone::Stone(int InitX, int InitY) :Conflict(InitX, InitY)
{
    Speed = 0;
    Visible = false;
    Id = 2;
}
Stone::~Stone() {}

//Tool
Tool::Tool(int InitX, int InitY) :Conflict(InitX, InitY)
{
    Speed = 0;
    Visible = false;
    Id = 3;
}
Tool::~Tool() {}

//Hole
Hole::Hole(int InitX, int InitY) :Conflict(InitX, InitY)
{
    Speed = 0;
    Visible = false;
    Id = 4;
}
Hole::~Hole() {}


int Point::GetId()
{
    return Id;
}


int Point::GetCollisionDown()
{//ВОЗВРАЩАЮТ КООРДИНАТУ ГРАНИЦЫ
    return (Y + CollisionDown);
}


void Point::SetCollisionDown(int NewCollisionDown)
{//УСТАНАВЛИВАЮТ СМЕЩЕНИЕ ДЛЯ ГРАНИЦ ОБЪЕКТА ОТНОСИТЕЛЬНО ЕГО НАЧАЛА КООРДИНАТ
    CollisionDown = NewCollisionDown;
}


int Point::GetCollisionUp()
{//ВОЗВРАЩАЮТ КООРДИНАТУ ГРАНИЦЫ
    return (Y - CollisionUp);
}


void Point::SetCollisionUp(int NewCollisionUp)
{//УСТАНАВЛИВАЮТ СМЕЩЕНИЕ ДЛЯ ГРАНИЦ ОБЪЕКТА ОТНОСИТЕЛЬНО ЕГО НАЧАЛА КООРДИНАТ
    CollisionUp = NewCollisionUp;
}


int Point::GetCollisionLeft()
{//ВОЗВРАЩАЮТ КООРДИНАТУ ГРАНИЦЫ
    return (X - CollisionLeft);
}


void Point::SetCollisionLeft(int NewCollisionLeft)
{//УСТАНАВЛИВАЮТ СМЕЩЕНИЕ ДЛЯ ГРАНИЦ ОБЪЕКТА ОТНОСИТЕЛЬНО ЕГО НАЧАЛА КООРДИНАТ
    CollisionLeft = NewCollisionLeft;
}


int Point::GetCollisionRight()
{//ВОЗВРАЩАЮТ КООРДИНАТУ ГРАНИЦЫ
    return (X + CollisionRight);
}


void Point::SetCollisionRight(int NewCollisionRight)
{//УСТАНАВЛИВАЮТ СМЕЩЕНИЕ ДЛЯ ГРАНИЦ ОБЪЕКТА ОТНОСИТЕЛЬНО ЕГО НАЧАЛА КООРДИНАТ
    CollisionRight = NewCollisionRight;
}


bool Point::GetCollisionEnabled()
{//включена колизия или нет
    return CollisionEnabled;
}


void Point::SetCollisionEnabled(bool NewCollisionEnabled)
{//УСТАНАВЛИВАЮТ СМЕЩЕНИЕ ДЛЯ ГРАНИЦ ОБЪЕКТА ОТНОСИТЕЛЬНО ЕГО НАЧАЛА КООРДИНАТ
    CollisionEnabled = NewCollisionEnabled;
}


void Point::Show()
{//Показать точку на экране
    Visible = true;
    SetPixel(hdc, X, Y, RGB(255, 0, 0));
    SetPixel(hdc, X + 1, Y, RGB(255, 0, 0));
    SetPixel(hdc, X, Y + 1, RGB(255, 0, 0));
    SetPixel(hdc, X + 1, Y + 1, RGB(255, 0, 0));
}


void Point::Hide()
{//Спрятать точку с экрана
    Visible = false;
    SetPixel(hdc, X, Y, RGB(242, 242, 242));
    SetPixel(hdc, X + 1, Y, RGB(242, 242, 242));
    SetPixel(hdc, X, Y + 1, RGB(242, 242, 242));
    SetPixel(hdc, X + 1, Y + 1, RGB(242, 242, 242));
}


void Point::MoveTo(int NewX, int NewY)
{//Переместить точку на экране
    Hide();
    X = NewX;
    Y = NewY;
    Show();
}


void Point::Drag(int Step)
{
    int FigX, FigY;
    FigX = GetX();
    FigY = GetY();
    //if(KEY_DOWN(VK_ESCAPE))//esc,27
        //break;
    //направление движения объекта.

    if (KEY_DOWN(VK_LEFT)&&(Speed < 20))//влево
    {
        Speed++;
    }//if
    if (KEY_DOWN(VK_RIGHT)&&(Speed > 10))//направо
    {
        Speed--;
    }//if
    if (KEY_DOWN(VK_UP)&&(Y - CollisionUp > 0))//Вверх
    {
        FigY -= Step;
        MoveTo(FigX, FigY);
        //Sleep(100);
    }//if

    if (KEY_DOWN(VK_DOWN)&&(Y + CollisionDown < 1080))//Вниз
    {
        FigY += Step;
        MoveTo(FigX, FigY);
        //Sleep(100);
    }//if
}//drag


int Point::GetSpeed()
{
    return Speed;
}


void Point::SetSpeed(int NewSpeed)
{
    Speed = NewSpeed;
}


int Point::GetHP()
{
    return HP;
}


void Point::SetHP(int NewHP)
{
    HP = NewHP;
}

//Car----------------------------------
void Car::Body()
{//кузов машины
    Rectangle(hdc, X, Y, X + 600, Y + 100);
    //Rectangle(hdc, X + 200, Y - 80, X + 600, Y);

    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);

}

void Car::Lights()
{//фары машины
    Rectangle(hdc, X + 4, Y + 10, X + 20, Y + 30);
}

void Car::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 600, Y - 80);
    MoveToEx(hdc, X + 600, Y - 80, NULL);
    LineTo(hdc, X + 600, Y);
}

void Car::Wheels()
{//колеса машины
    Ellipse(hdc, X + 100 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis, 
        X + 100 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
    Ellipse(hdc, X + 500 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 500 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
}

void Car::Show()
{//Показать машину на экране
    Visible = true;
    CollisionEnabled = true;
    HPEN PenB = CreatePen(PS_SOLID, 4, RGB(0, 0, 0));//черный цвет контура
    HPEN PenY = CreatePen(PS_SOLID, 4, RGB(255, 255, 0));//желтый цвет контура
    HPEN PenR = CreatePen(PS_SOLID, 4, RGB(255, 0, 0));//красный цвет контура
    HBRUSH WhiteBrush = CreateSolidBrush(RGB(255, 255, 255)); // Белая заливка

    int CarLeft = 0;                               //левая граница
    int CarRight = 600;                            //правая граница
    int CarUp = 80;                                //верхняя граница
    int CarDown = 100;                             //нижняя граница

    SetCollisionLeft(CarLeft);//устанавливаем границы
    SetCollisionRight(CarRight);
    SetCollisionUp(CarUp);
    SetCollisionDown(CarDown);

    //кузов машины
    SelectObject(hdc, WhiteBrush);
    SelectObject(hdc, PenB);
    Body();
    Roof();

    //колеса машины
    Wheels();

    //фары машины
    SelectObject(hdc, PenY);
    Lights();

    SelectObject(hdc, PenR);

    DeleteObject(PenB);//очищаем память от объекта
    DeleteObject(PenY);//очищаем память от объекта
    DeleteObject(PenR);//очищаем память от объекта
    DeleteObject(WhiteBrush);//очищаем память от объекта
}

void Car::Hide()
{//Показать машину на экране
    Visible = false;
    CollisionEnabled = false;
    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
    HBRUSH WhiteBrush = CreateSolidBrush(RGB(255, 255, 255)); // Белая заливка
    SelectObject(hdc, PenW);
    SelectObject(hdc, WhiteBrush);
    Body();
    //Rectangle(hdc, X + 190, Y + 20, X + 220, Y + 60);
    Lights();
    Wheels();
    Roof();

    DeleteObject(PenW);//очищаем память от объекта
}
//-------------------------------------

//SportCar----------------------------------
void SportCar::Body()
{//кузов в стиле Lamborghini Countach - угловатый и агрессивный
    // Основной корпус - очень низкий

    // Передняя часть - клиновидная
    MoveToEx(hdc, X, Y, NULL);
    LineTo(hdc, X, Y - 30);
    MoveToEx(hdc, X, Y - 30, NULL);
    LineTo(hdc, X + 100, Y - 63);

    MoveToEx(hdc, X + 100, Y - 63, NULL);
    LineTo(hdc, X + 160, Y - 75);

    MoveToEx(hdc, X + 160, Y - 75, NULL);
    LineTo(hdc, X + 220, Y - 100);
    MoveToEx(hdc, X + 220, Y - 100, NULL);
    LineTo(hdc, X + 235, Y - 105);


    MoveToEx(hdc, X + 470, Y, NULL);
    LineTo(hdc, X, Y);


    MoveToEx(hdc, X + 160, Y - 75, NULL);
    LineTo(hdc, X + 370, Y - 83);

    MoveToEx(hdc, X + 370, Y - 83, NULL);
    LineTo(hdc, X + 400, Y - 90);

    MoveToEx(hdc, X + 400, Y - 90, NULL);
    LineTo(hdc, X + 435, Y - 93);
}

void SportCar::Lights()
{}

void SportCar::Roof()
{//очень низкая угловатая крыша как у Countach
    MoveToEx(hdc, X + 235, Y - 105, NULL);
    LineTo(hdc, X + 330, Y - 105);

    MoveToEx(hdc, X + 330, Y - 105, NULL);
    LineTo(hdc, X + 380, Y - 100);

    MoveToEx(hdc, X + 380, Y - 100, NULL);
    LineTo(hdc, X + 500, Y - 85);

    MoveToEx(hdc, X + 500, Y - 85, NULL);
    LineTo(hdc, X + 495, Y - 35);

    MoveToEx(hdc, X + 495, Y - 35, NULL);
    LineTo(hdc, X + 485, Y - 15);

    MoveToEx(hdc, X + 485, Y - 15, NULL);
    LineTo(hdc, X + 470, Y);
}

void SportCar::Wheels()
{//колеса машины
    Ellipse(hdc, X + 120 - FrontWheelRaduis, Y - 15 - FrontWheelRaduis,
        X + 120 + FrontWheelRaduis, Y - 15 + FrontWheelRaduis);
    Ellipse(hdc, X + 400 - RearWheelRaduis, Y - 20 - RearWheelRaduis,
        X + 400 + RearWheelRaduis, Y - 20 + RearWheelRaduis);
}

void SportCar::Show()
{//Показать машину на экране
    Visible = true;
    CollisionEnabled = true;
    HPEN PenB = CreatePen(PS_SOLID, 4, RGB(0, 0, 0));//черный цвет контура
    HPEN PenY = CreatePen(PS_SOLID, 4, RGB(255, 255, 0));//желтый цвет контура
    HPEN PenR = CreatePen(PS_SOLID, 4, RGB(255, 0, 0));//красный цвет контура
    HBRUSH WhiteBrush = CreateSolidBrush(RGB(255, 255, 255)); // Белая заливка

    int CarLeft = 0;                               //левая граница
    int CarRight = 470;                            //правая граница
    int CarUp = 105;                                //верхняя граница
    int CarDown = 0;                             //нижняя граница

    SetCollisionLeft(CarLeft);//устанавливаем границы
    SetCollisionRight(CarRight);
    SetCollisionUp(CarUp);
    SetCollisionDown(CarDown);

    //кузов машины
    SelectObject(hdc, WhiteBrush);
    SelectObject(hdc, PenB);
    Body();
    Roof();
    

    //колеса машины
    Wheels();

    //фары машины
    SelectObject(hdc, PenY);
    Lights();

    SelectObject(hdc, PenR);

    DeleteObject(PenB);//очищаем память от объекта
    DeleteObject(PenY);//очищаем память от объекта
    DeleteObject(PenR);//очищаем память от объекта
    DeleteObject(WhiteBrush);//очищаем память от объекта
}

void SportCar::Hide()
{//Показать машину на экране
    Visible = false;
    CollisionEnabled = false;
    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));

    SelectObject(hdc, PenW);
    Body();
    Lights();
    Wheels();
    Roof();

    DeleteObject(PenW);//очищаем память от объекта
}
//-------------------------------------

//FelonCar----------------------------------

void FelonCar::Show()
{//Показать машину на экране
    Visible = true;
    CollisionEnabled = true;
    HPEN PenB = CreatePen(PS_SOLID, 4, RGB(0, 0, 0));//черный цвет контура
    HPEN PenY = CreatePen(PS_SOLID, 4, RGB(255, 255, 0));//желтый цвет контура
    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));//красный цвет контура
    HBRUSH BlackBrush = CreateSolidBrush(RGB(0, 0, 0)); // Черная заливка
    HBRUSH YellowBrush = CreateSolidBrush(RGB(255, 255, 0)); // Желтая заливка

    int CarLeft = 0;                               //левая граница
    int CarRight = 600;                            //правая граница
    int CarUp = 80;                                //верхняя граница
    int CarDown = 100;                             //нижняя граница

    SetCollisionLeft(CarLeft);//устанавливаем границы
    SetCollisionRight(CarRight);
    SetCollisionUp(CarUp);
    SetCollisionDown(CarDown);

    //кузов машины
    SelectObject(hdc, BlackBrush);
    SelectObject(hdc, PenB);
    Body();
    Roof();

    //колеса машины
    SelectObject(hdc, PenW);
    Wheels();

    //фары машины
    SelectObject(hdc, PenY);
    SelectObject(hdc, YellowBrush);
    Lights();

    DeleteObject(PenB);//очищаем память от объекта
    DeleteObject(PenY);//очищаем память от объекта
    DeleteObject(PenW);//очищаем память от объекта
    DeleteObject(BlackBrush);//очищаем память от объекта
    DeleteObject(YellowBrush);//очищаем память от объекта
}

void FelonCar::Hide()
{//Показать машину на экране
    Visible = false;
    CollisionEnabled = false;
    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));

    SelectObject(hdc, PenW);
    Body();
    Lights();
    Wheels();
    Roof();

    DeleteObject(PenW);//очищаем память от объекта
}
//-------------------------------------

//FrontBrokenCar-----------------------
void FrontBrokenCar::Body()
{//кузов машины
    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 20, Y + 20);

    MoveToEx(hdc, X + 20, Y + 20, NULL);
    LineTo(hdc, X + 15, Y + 40);

    MoveToEx(hdc, X + 15, Y + 40, NULL);
    LineTo(hdc, X + 30, Y + 100);

    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 50, Y - 30);
    MoveToEx(hdc, X + 50, Y - 30, NULL);
    LineTo(hdc, X + 200, Y);

    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 600, Y);
    MoveToEx(hdc, X + 600, Y, NULL);
    LineTo(hdc, X + 600, Y + 100);
    MoveToEx(hdc, X + 600, Y + 100, NULL);
    LineTo(hdc, X + 30, Y + 100);

    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);

}

void FrontBrokenCar::Lights()
{//фары машины
}

void FrontBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 600, Y - 80);
    MoveToEx(hdc, X + 600, Y - 80, NULL);
    LineTo(hdc, X + 600, Y);
}
//-------------------------------------

//RearBrokenCar------------------------
void RearBrokenCar::Body()
{//кузов машины
    MoveToEx(hdc, X, Y, NULL);
    LineTo(hdc, X + 590, Y);

    MoveToEx(hdc, X + 590, Y, NULL);
    LineTo(hdc, X + 570, Y + 40);
    MoveToEx(hdc, X + 570, Y + 40, NULL);
    LineTo(hdc, X + 580, Y + 100);

    MoveToEx(hdc, X + 580, Y + 100, NULL);
    LineTo(hdc, X, Y + 100);

    MoveToEx(hdc, X, Y + 100, NULL);
    LineTo(hdc, X, Y);


    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);
}

void RearBrokenCar::Lights()
{//фары машины
    Rectangle(hdc, X + 4, Y + 10, X + 20, Y + 30);
}

void RearBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 595, Y - 80);

    MoveToEx(hdc, X + 595, Y - 80, NULL);
    LineTo(hdc, X + 590, Y - 50);

    MoveToEx(hdc, X + 590, Y - 60, NULL);
    LineTo(hdc, X + 590, Y);
}
//-------------------------------------

//RoofBrokenCar------------------------
void RoofBrokenCar::Body()
{//кузов машины
    Rectangle(hdc, X, Y, X + 600, Y + 100);

    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);
}

void RoofBrokenCar::Lights()
{//фары машины
    Rectangle(hdc, X + 4, Y + 10, X + 20, Y + 30);
}

void RoofBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 350, Y - 60);
    MoveToEx(hdc, X + 350, Y - 60, NULL);
    LineTo(hdc, X + 600, Y - 80);
    MoveToEx(hdc, X + 600, Y - 80, NULL);
    LineTo(hdc, X + 600, Y);
}
//-------------------------------------

//WheelBrokenCar-----------------------
void WheelBrokenCar::Body()
{//кузов машины
    Rectangle(hdc, X, Y, X + 600, Y + 100);

    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);
}

void WheelBrokenCar::Lights()
{//фары машины
    Rectangle(hdc, X + 4, Y + 10, X + 20, Y + 30);
}

void WheelBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 600, Y - 80);
    MoveToEx(hdc, X + 600, Y - 80, NULL);
    LineTo(hdc, X + 600, Y);
}

void WheelBrokenCar::Wheels()
{//колеса машины
    Rectangle(hdc, X + 100 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 100 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
    Ellipse(hdc, X + 500 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 500 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
}
//-------------------------------------

//WheelFrontBrokenCar------------------
void WheelFrontBrokenCar::Body()
{//кузов машины
    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 20, Y + 20);

    MoveToEx(hdc, X + 20, Y + 20, NULL);
    LineTo(hdc, X + 15, Y + 40);

    MoveToEx(hdc, X + 15, Y + 40, NULL);
    LineTo(hdc, X + 30, Y + 100);

    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 50, Y - 30);
    MoveToEx(hdc, X + 50, Y - 30, NULL);
    LineTo(hdc, X + 200, Y);

    MoveToEx(hdc, X + 10, Y, NULL);
    LineTo(hdc, X + 600, Y);
    MoveToEx(hdc, X + 600, Y, NULL);
    LineTo(hdc, X + 600, Y + 100);
    MoveToEx(hdc, X + 600, Y + 100, NULL);
    LineTo(hdc, X + 30, Y + 100);

    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);
}

void WheelFrontBrokenCar::Lights()
{//фары машины
}

void WheelFrontBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 600, Y - 80);
    MoveToEx(hdc, X + 600, Y - 80, NULL);
    LineTo(hdc, X + 600, Y);
}

void WheelFrontBrokenCar::Wheels()
{//колеса машины
    Rectangle(hdc, X + 100 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 100 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
    Ellipse(hdc, X + 500 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 500 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
}
//-------------------------------------

//WheelRearBrokenCar-------------------
void WheelRearBrokenCar::Body()
{//кузов машины
    MoveToEx(hdc, X, Y, NULL);
    LineTo(hdc, X + 590, Y);

    MoveToEx(hdc, X + 590, Y, NULL);
    LineTo(hdc, X + 570, Y + 40);
    MoveToEx(hdc, X + 570, Y + 40, NULL);
    LineTo(hdc, X + 580, Y + 100);

    MoveToEx(hdc, X + 580, Y + 100, NULL);
    LineTo(hdc, X, Y + 100);

    MoveToEx(hdc, X, Y + 100, NULL);
    LineTo(hdc, X, Y);


    MoveToEx(hdc, X + 200, Y, NULL);
    LineTo(hdc, X + 200, Y - 80);
}

void WheelRearBrokenCar::Lights()
{//фары машины
    Rectangle(hdc, X + 4, Y + 10, X + 20, Y + 30);
}

void WheelRearBrokenCar::Roof()
{//крыша машины
    MoveToEx(hdc, X + 200, Y - 80, NULL);
    LineTo(hdc, X + 595, Y - 80);

    MoveToEx(hdc, X + 595, Y - 80, NULL);
    LineTo(hdc, X + 590, Y - 50);

    MoveToEx(hdc, X + 590, Y - 60, NULL);
    LineTo(hdc, X + 590, Y);
}

void WheelRearBrokenCar::Wheels()
{//колеса машины
    Rectangle(hdc, X + 100 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 100 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
    Ellipse(hdc, X + 500 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 500 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);
}
//-------------------------------------

//WheelRoofBrokenCar------------------------
void WheelRoofBrokenCar::Wheels()
{//колеса машины
    Ellipse(hdc, X + 100 - FrontWheelRaduis, Y + 100 - FrontWheelRaduis,
        X + 100 + FrontWheelRaduis, Y + 100 + FrontWheelRaduis);

    MoveToEx(hdc, X + 500, Y + 40, NULL);
    LineTo(hdc, X + 440, Y + 100 + FrontWheelRaduis);
    MoveToEx(hdc, X + 500, Y + 40, NULL);
    LineTo(hdc, X + 560, Y + 100 + FrontWheelRaduis);
    MoveToEx(hdc, X + 440, Y + 100 + FrontWheelRaduis, NULL);
    LineTo(hdc, X + 560, Y + 100 + FrontWheelRaduis);
    //Ellipse(hdc, X + 500 - WheelRaduis, Y + 100 - WheelRaduis, X + 500 + WheelRaduis, Y + 100 + WheelRaduis);
}
//-------------------------------------

void Stone::Show()
{//показать камень
    CollisionEnabled = true;
    HPEN PenG = CreatePen(PS_SOLID, 4, RGB(128, 128, 128));//серый цвет контура
    HPEN PenGL = CreatePen(PS_SOLID, 4, RGB(200, 200, 200));//серый цвет контура
    HBRUSH WhiteBrush = CreateSolidBrush(RGB(255, 255, 255)); // Белая заливка

    int StoneLeft = 60;                               //левая граница
    int StoneRight = 50;                            //правая граница
    int StoneUp = 0;                                //верхняя граница
    int StoneDown = 130;                             //нижняя граница

    SetCollisionLeft(StoneLeft);//устанавливаем границы
    SetCollisionRight(StoneRight);
    SetCollisionUp(StoneUp);
    SetCollisionDown(StoneDown);

    SelectObject(hdc, PenG);
    MoveToEx(hdc, X, Y, NULL);
    LineTo(hdc, X + 20, Y);
    SelectObject(hdc, PenGL);
    LineTo(hdc, X + 40, Y + 130);

    SelectObject(hdc, PenG);
    MoveToEx(hdc, X + 20, Y, NULL);
    LineTo(hdc, X + 40, Y + 70);

    MoveToEx(hdc, X + 40, Y + 70, NULL);
    LineTo(hdc, X + 50, Y + 130);

    MoveToEx(hdc, X + 50, Y + 130, NULL);
    LineTo(hdc, X - 60, Y + 130);

    MoveToEx(hdc, X - 60, Y + 130, NULL);
    LineTo(hdc, X - 30, Y + 80);

    MoveToEx(hdc, X - 30, Y + 80, NULL);
    LineTo(hdc, X - 20, Y + 20);

    MoveToEx(hdc, X - 20, Y + 20, NULL);
    LineTo(hdc, X, Y);

    DeleteObject(PenG);
}


void Stone::Hide()
{//показать камень
    CollisionEnabled = false;

    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));//серый цвет контура

    int StoneLeft = 60;                               //левая граница
    int StoneRight = 50;                            //правая граница
    int StoneUp = 0;                                //верхняя граница
    int StoneDown = 130;                             //нижняя граница

    SetCollisionLeft(StoneLeft);//устанавливаем границы
    SetCollisionRight(StoneRight);
    SetCollisionUp(StoneUp);
    SetCollisionDown(StoneDown);

    SelectObject(hdc, PenW);
    MoveToEx(hdc, X, Y, NULL);
    LineTo(hdc, X + 20, Y);
    LineTo(hdc, X + 40, Y + 130);

    MoveToEx(hdc, X + 20, Y, NULL);
    LineTo(hdc, X + 40, Y + 70);

    MoveToEx(hdc, X + 40, Y + 70, NULL);
    LineTo(hdc, X + 50, Y + 130);

    MoveToEx(hdc, X + 50, Y + 130, NULL);
    LineTo(hdc, X - 60, Y + 130);

    MoveToEx(hdc, X - 60, Y + 130, NULL);
    LineTo(hdc, X - 30, Y + 80);

    MoveToEx(hdc, X - 30, Y + 80, NULL);
    LineTo(hdc, X - 20, Y + 20);

    MoveToEx(hdc, X - 20, Y + 20, NULL);
    LineTo(hdc, X, Y);

    DeleteObject(PenW);
}


void Tool::Show()
{//показать инструмент
    Visible = true;
    CollisionEnabled = true;

    HPEN PenDark = CreatePen(PS_SOLID, 4, RGB(80, 80, 80));    // темно-серый для основного контура
    HPEN PenMedium = CreatePen(PS_SOLID, 3, RGB(120, 120, 120)); // средний серый для деталей
    HPEN PenLight = CreatePen(PS_SOLID, 2, RGB(160, 160, 160));  // светлый серый для мелких элементов

    int ToolboxLeft = 120;
    int ToolboxRight = 120;
    int ToolboxUp = 0;
    int ToolboxDown = 120;

    SetCollisionLeft(ToolboxLeft);
    SetCollisionRight(ToolboxRight);
    SetCollisionUp(ToolboxUp);
    SetCollisionDown(ToolboxDown);

    SelectObject(hdc, PenDark);

    // Основной корпус ящика (увеличенный)
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X + 100, Y + 30);
    LineTo(hdc, X + 100, Y + 100);
    LineTo(hdc, X - 100, Y + 100);
    LineTo(hdc, X - 100, Y + 30);

    // Верхняя крышка (массивная)
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X - 90, Y + 10);
    LineTo(hdc, X + 90, Y + 10);
    LineTo(hdc, X + 100, Y + 30);

    // Боковые стенки крышки
    MoveToEx(hdc, X - 90, Y + 10, NULL);
    LineTo(hdc, X - 90, Y + 20);
    LineTo(hdc, X + 90, Y + 20);
    LineTo(hdc, X + 90, Y + 10);

    // Основная ручка ящика (большая)
    SelectObject(hdc, PenMedium);
    MoveToEx(hdc, X - 40, Y + 15, NULL);
    LineTo(hdc, X + 40, Y + 15);
    LineTo(hdc, X + 40, Y + 20);
    LineTo(hdc, X - 40, Y + 20);
    LineTo(hdc, X - 40, Y + 15);

    // Выдвижные ящики (больше и больше отделений)
    SelectObject(hdc, PenDark);

    // Верхний ящик
    MoveToEx(hdc, X - 90, Y + 35, NULL);
    LineTo(hdc, X + 90, Y + 35);
    LineTo(hdc, X + 90, Y + 50);
    LineTo(hdc, X - 90, Y + 50);
    LineTo(hdc, X - 90, Y + 35);

    // Второй ящик
    MoveToEx(hdc, X - 90, Y + 53, NULL);
    LineTo(hdc, X + 90, Y + 53);
    LineTo(hdc, X + 90, Y + 68);
    LineTo(hdc, X - 90, Y + 68);
    LineTo(hdc, X - 90, Y + 53);

    // Третий ящик
    MoveToEx(hdc, X - 90, Y + 71, NULL);
    LineTo(hdc, X + 90, Y + 71);
    LineTo(hdc, X + 90, Y + 86);
    LineTo(hdc, X - 90, Y + 86);
    LineTo(hdc, X - 90, Y + 71);

    // Нижний ящик (самый большой)
    MoveToEx(hdc, X - 90, Y + 89, NULL);
    LineTo(hdc, X + 90, Y + 89);
    LineTo(hdc, X + 90, Y + 100);
    LineTo(hdc, X - 90, Y + 100);
    LineTo(hdc, X - 90, Y + 89);

    // Ручки выдвижных ящиков (крупнее)
    SelectObject(hdc, PenMedium);
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 38 + i * 18;
        MoveToEx(hdc, X - 30, yPos, NULL);
        LineTo(hdc, X + 30, yPos);
        LineTo(hdc, X + 30, yPos + 5);
        LineTo(hdc, X - 30, yPos + 5);
        LineTo(hdc, X - 30, yPos);
    }

    // Замки на ящиках (крупнее)
    SelectObject(hdc, PenLight);
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 40 + i * 18;
        Ellipse(hdc, X + 70, yPos - 2, X + 80, yPos + 7);
    }

    // Боковые ручки для переноски (массивные)
    SelectObject(hdc, PenMedium);
    // Левая ручка
    MoveToEx(hdc, X - 105, Y + 40, NULL);
    LineTo(hdc, X - 115, Y + 40);
    LineTo(hdc, X - 115, Y + 70);
    LineTo(hdc, X - 105, Y + 70);
    LineTo(hdc, X - 105, Y + 40);

    // Правая ручка
    MoveToEx(hdc, X + 105, Y + 40, NULL);
    LineTo(hdc, X + 115, Y + 40);
    LineTo(hdc, X + 115, Y + 70);
    LineTo(hdc, X + 105, Y + 70);
    LineTo(hdc, X + 105, Y + 40);

    // Ножки ящика (крупные)
    SelectObject(hdc, PenDark);
    for (int i = 0; i < 4; i++) {
        int xPos = X - 80 + i * 53;
        MoveToEx(hdc, xPos, Y + 100, NULL);
        LineTo(hdc, xPos - 5, Y + 110);
        LineTo(hdc, xPos + 5, Y + 110);
        LineTo(hdc, xPos, Y + 100);
    }

    // Декоративные элементы (ребра жесткости - больше)
    SelectObject(hdc, PenLight);
    for (int i = 0; i < 3; i++) {
        int xPos = X - 50 + i * 50;
        MoveToEx(hdc, xPos, Y + 30, NULL);
        LineTo(hdc, xPos, Y + 100);
    }

    // Наклейка/маркировка на ящике (крупнее)
    SelectObject(hdc, PenMedium);
    MoveToEx(hdc, X - 20, Y + 60, NULL);
    LineTo(hdc, X + 20, Y + 60);
    LineTo(hdc, X + 20, Y + 70);
    LineTo(hdc, X - 20, Y + 70);
    LineTo(hdc, X - 20, Y + 60);

    // Дополнительные боковые панели
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X - 110, Y + 35);
    LineTo(hdc, X - 110, Y + 95);
    LineTo(hdc, X - 100, Y + 100);

    MoveToEx(hdc, X + 100, Y + 30, NULL);
    LineTo(hdc, X + 110, Y + 35);
    LineTo(hdc, X + 110, Y + 95);
    LineTo(hdc, X + 100, Y + 100);

    // Вентиляционные отверстия
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 75 + i * 5;
        MoveToEx(hdc, X - 85, yPos, NULL);
        LineTo(hdc, X - 75, yPos);

        MoveToEx(hdc, X + 75, yPos, NULL);
        LineTo(hdc, X + 85, yPos);
    }

    DeleteObject(PenDark);
    DeleteObject(PenMedium);
    DeleteObject(PenLight);
}


void Tool::Hide()
{//спрятать инструмент
    Visible = false;
    CollisionEnabled = true;

    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));

    int ToolboxLeft = 120;
    int ToolboxRight = 120;
    int ToolboxUp = 0;
    int ToolboxDown = 120;

    SetCollisionLeft(ToolboxLeft);
    SetCollisionRight(ToolboxRight);
    SetCollisionUp(ToolboxUp);
    SetCollisionDown(ToolboxDown);

    SelectObject(hdc, PenW);

    // Основной корпус ящика (увеличенный)
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X + 100, Y + 30);
    LineTo(hdc, X + 100, Y + 100);
    LineTo(hdc, X - 100, Y + 100);
    LineTo(hdc, X - 100, Y + 30);

    // Верхняя крышка (массивная)
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X - 90, Y + 10);
    LineTo(hdc, X + 90, Y + 10);
    LineTo(hdc, X + 100, Y + 30);

    // Боковые стенки крышки
    MoveToEx(hdc, X - 90, Y + 10, NULL);
    LineTo(hdc, X - 90, Y + 20);
    LineTo(hdc, X + 90, Y + 20);
    LineTo(hdc, X + 90, Y + 10);

    // Основная ручка ящика (большая)
    SelectObject(hdc, PenW);
    MoveToEx(hdc, X - 40, Y + 15, NULL);
    LineTo(hdc, X + 40, Y + 15);
    LineTo(hdc, X + 40, Y + 20);
    LineTo(hdc, X - 40, Y + 20);
    LineTo(hdc, X - 40, Y + 15);

    // Выдвижные ящики (больше и больше отделений)
    SelectObject(hdc, PenW);

    // Верхний ящик
    MoveToEx(hdc, X - 90, Y + 35, NULL);
    LineTo(hdc, X + 90, Y + 35);
    LineTo(hdc, X + 90, Y + 50);
    LineTo(hdc, X - 90, Y + 50);
    LineTo(hdc, X - 90, Y + 35);

    // Второй ящик
    MoveToEx(hdc, X - 90, Y + 53, NULL);
    LineTo(hdc, X + 90, Y + 53);
    LineTo(hdc, X + 90, Y + 68);
    LineTo(hdc, X - 90, Y + 68);
    LineTo(hdc, X - 90, Y + 53);

    // Третий ящик
    MoveToEx(hdc, X - 90, Y + 71, NULL);
    LineTo(hdc, X + 90, Y + 71);
    LineTo(hdc, X + 90, Y + 86);
    LineTo(hdc, X - 90, Y + 86);
    LineTo(hdc, X - 90, Y + 71);

    // Нижний ящик (самый большой)
    MoveToEx(hdc, X - 90, Y + 89, NULL);
    LineTo(hdc, X + 90, Y + 89);
    LineTo(hdc, X + 90, Y + 100);
    LineTo(hdc, X - 90, Y + 100);
    LineTo(hdc, X - 90, Y + 89);

    // Ручки выдвижных ящиков (крупнее)
    SelectObject(hdc, PenW);
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 38 + i * 18;
        MoveToEx(hdc, X - 30, yPos, NULL);
        LineTo(hdc, X + 30, yPos);
        LineTo(hdc, X + 30, yPos + 5);
        LineTo(hdc, X - 30, yPos + 5);
        LineTo(hdc, X - 30, yPos);
    }

    // Замки на ящиках (крупнее)
    SelectObject(hdc, PenW);
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 40 + i * 18;
        Ellipse(hdc, X + 70, yPos - 2, X + 80, yPos + 7);
    }

    // Боковые ручки для переноски (массивные)
    SelectObject(hdc, PenW);
    // Левая ручка
    MoveToEx(hdc, X - 105, Y + 40, NULL);
    LineTo(hdc, X - 115, Y + 40);
    LineTo(hdc, X - 115, Y + 70);
    LineTo(hdc, X - 105, Y + 70);
    LineTo(hdc, X - 105, Y + 40);

    // Правая ручка
    MoveToEx(hdc, X + 105, Y + 40, NULL);
    LineTo(hdc, X + 115, Y + 40);
    LineTo(hdc, X + 115, Y + 70);
    LineTo(hdc, X + 105, Y + 70);
    LineTo(hdc, X + 105, Y + 40);

    // Ножки ящика (крупные)
    SelectObject(hdc, PenW);
    for (int i = 0; i < 4; i++) {
        int xPos = X - 80 + i * 53;
        MoveToEx(hdc, xPos, Y + 100, NULL);
        LineTo(hdc, xPos - 5, Y + 110);
        LineTo(hdc, xPos + 5, Y + 110);
        LineTo(hdc, xPos, Y + 100);
    }

    // Декоративные элементы (ребра жесткости - больше)
    SelectObject(hdc, PenW);
    for (int i = 0; i < 3; i++) {
        int xPos = X - 50 + i * 50;
        MoveToEx(hdc, xPos, Y + 30, NULL);
        LineTo(hdc, xPos, Y + 100);
    }

    // Наклейка/маркировка на ящике (крупнее)
    SelectObject(hdc, PenW);
    MoveToEx(hdc, X - 20, Y + 60, NULL);
    LineTo(hdc, X + 20, Y + 60);
    LineTo(hdc, X + 20, Y + 70);
    LineTo(hdc, X - 20, Y + 70);
    LineTo(hdc, X - 20, Y + 60);

    // Дополнительные боковые панели
    MoveToEx(hdc, X - 100, Y + 30, NULL);
    LineTo(hdc, X - 110, Y + 35);
    LineTo(hdc, X - 110, Y + 95);
    LineTo(hdc, X - 100, Y + 100);

    MoveToEx(hdc, X + 100, Y + 30, NULL);
    LineTo(hdc, X + 110, Y + 35);
    LineTo(hdc, X + 110, Y + 95);
    LineTo(hdc, X + 100, Y + 100);

    // Вентиляционные отверстия
    for (int i = 0; i < 4; i++) {
        int yPos = Y + 75 + i * 5;
        MoveToEx(hdc, X - 85, yPos, NULL);
        LineTo(hdc, X - 75, yPos);

        MoveToEx(hdc, X + 75, yPos, NULL);
        LineTo(hdc, X + 85, yPos);
    }

    DeleteObject(PenW);

}


void Hole::Show()
{
    Visible = true;
    CollisionEnabled = true;
    HPEN PenDG = CreatePen(PS_SOLID, 4, RGB(100, 100, 100));//цвет фона
    HPEN PenDDG = CreatePen(PS_SOLID, 4, RGB(70, 70, 70));//цвет фона

    int HoleLeft = 30;                               //левая граница
    int HoleRight = 80;                            //правая граница
    int HoleUp = 30;                                //верхняя граница
    int HoleDown = 80;                             //нижняя граница

    SetCollisionLeft(HoleLeft);//устанавливаем границы
    SetCollisionRight(HoleRight);
    SetCollisionUp(HoleUp);
    SetCollisionDown(HoleDown);

    SelectObject(hdc, PenDG);
    Ellipse(hdc, X - 80, Y - 30, X + 80, Y + 30);
    MoveToEx(hdc, X - 80, Y, NULL);
    SelectObject(hdc, PenDDG);
    LineTo(hdc, X, Y + 30);
    MoveToEx(hdc, X, Y + 30, NULL);
    LineTo(hdc, X + 80, Y);

    DeleteObject(PenDG);
    DeleteObject(PenDDG);
}


void Hole::Hide()
{
    Visible = true;
    CollisionEnabled = true;
    HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));//цвет фона

    int HoleLeft = 30;                               //левая граница
    int HoleRight = 80;                            //правая граница
    int HoleUp = 30;                                //верхняя граница
    int HoleDown = 80;                             //нижняя граница

    SetCollisionLeft(HoleLeft);//устанавливаем границы
    SetCollisionRight(HoleRight);
    SetCollisionUp(HoleUp);
    SetCollisionDown(HoleDown);

    SelectObject(hdc, PenW);
    Ellipse(hdc, X - 80, Y - 30, X + 80, Y + 30);
    MoveToEx(hdc, X - 80, Y, NULL);
    LineTo(hdc, X, Y + 30);
    MoveToEx(hdc, X, Y + 30, NULL);
    LineTo(hdc, X + 80, Y);

    DeleteObject(PenW);
}


void Road::Show()
{
    Visible = true;
    HPEN PenGray = CreatePen(PS_SOLID, 5, RGB(100, 100, 100));  // серый для дороги

    // Рисуем дорожное полотно
    SelectObject(hdc, PenGray);
    // Разметка полос (прерывистая)
    int laneDivider1 = X + 100;
    for (int i = 0; i < 3840; i += 120) {
        MoveToEx(hdc, X + i, Y, NULL);
        LineTo(hdc, X + i + 90, Y);
    }

    DeleteObject(PenGray);
}


void Road::Hide()
{
    Visible = true;
    HPEN PenW = CreatePen(PS_SOLID, 5, RGB(255, 255, 255));  // серый для дороги

    // Рисуем дорожное полотно
    SelectObject(hdc, PenW);
    // Разметка полос (прерывистая)
    int laneDivider1 = X + 100;
    for (int i = 0; i < 3840; i += 120) {
        MoveToEx(hdc, X + i, Y, NULL);
        LineTo(hdc, X + i + 90, Y);
    }

    DeleteObject(PenW);
}


int CheckCollision(Point* Obj   //объект
    , Point* ConflictObj) //конфликтный объект
{
    int ObjId = Obj->GetId();
    int ConfObjId = ConflictObj->GetId();
    /*
    if ((ObjId == 12 || ObjId == 13 || ObjId == 14) && ConfObjId == 2)
    {//если сломаны
        return 0;
    }
    if (ObjId == 11 && ConfObjId == 3)
    {//если целые
        return 0;
    }
    if (ObjId == 15 && ConfObjId == 4)
    {//если колесу плохо
        return 0;
    }*/

    //столкновение слева
    if (Obj->GetCollisionLeft() >= ConflictObj->GetCollisionLeft() &&
        Obj->GetCollisionLeft() <= ConflictObj->GetCollisionRight() &&
        Obj->GetCollisionDown() >= ConflictObj->GetCollisionUp() &&
        Obj->GetCollisionUp() <= ConflictObj->GetCollisionDown())
    {
        return 2;
    }
    //столкновение справа
    if (Obj->GetCollisionRight() >= ConflictObj->GetCollisionLeft() &&
        Obj->GetCollisionRight() <= ConflictObj->GetCollisionRight() &&
        Obj->GetCollisionDown() >= ConflictObj->GetCollisionUp() &&
        Obj->GetCollisionUp() <= ConflictObj->GetCollisionDown())
    {
        return 3;
    }
    //столкновение сверху
    if (Obj->GetCollisionUp() >= ConflictObj->GetCollisionUp() &&
        Obj->GetCollisionUp() <= ConflictObj->GetCollisionDown() &&
        Obj->GetCollisionRight() >= ConflictObj->GetCollisionLeft() &&
        Obj->GetCollisionLeft() <= ConflictObj->GetCollisionRight())
    {
        return 4;
    }
    /*
    //столкновение снизу
    if (Obj->GetCollisionDown() >= ConflictObj->GetCollisionUp() &&
        Obj->GetCollisionDown() <= ConflictObj->GetCollisionDown() &&
        Obj->GetCollisionRight() >= ConflictObj->GetCollisionLeft() &&
        Obj->GetCollisionLeft() <= ConflictObj->GetCollisionRight())
    {
        return 5;
    }*/
    //}
    return 0;
}


// Функция для отображения экрана GAME OVER
void ShowGameOver(int Score) {
    wstring OutScore = to_wstring(Score);
    // Создаем черный фон
    HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
    HPEN PenWhite = CreatePen(PS_SOLID, 5, RGB(255, 255, 255));//белый 

    SelectObject(hdc, PenWhite);
    Rectangle(hdc, 0, 0, 1920, 1080);

    DeleteObject(PenWhite);
    // Текст GAME OVER
    SetTextColor(hdc, RGB(0, 0, 0)); // черный цвет
    SetBkColor(hdc, RGB(255, 255, 255)); // Черный фон
    SetTextAlign(hdc, TA_CENTER);
    SetTextCharacterExtra(hdc, 10);
    OutScore = to_wstring(Score);

    // Рисуем основную надпись GAME OVER
    TextOutW(hdc, 960, 300, L"GAME OVER", 9);
    TextOutW(hdc, 960, 400, L"SCORE:", 6);
    TextOutW(hdc, 960, 500, OutScore.c_str(), OutScore.length());
}


void GenerateRandomPosition(int& X, int& Y)
{//генерация случайных координат
    // Генерация позиции по X от -1920 до -600
    X = rand() % 1321 - 1920; // 1321 = (-600) - (-1920) + 1

    // Генерация позиции по Y: либо от 150 до 400, либо от 600 до 850
    if (rand() % 2 == 0) {
        // Верхняя зона: 150-400
        Y = rand() % 251 + 150; // 251 = 400 - 150 + 1
    }
    else {
        // Нижняя зона: 600-850
        Y = rand() % 251 + 600; // 251 = 850 - 600 + 1
    }
}
//end Methods.cpp


void StartGame()
{
    bool pressed = false;
    int counter = 3;//таймер 3 секунды
    HPEN PenWhite = CreatePen(PS_SOLID, 5, RGB(255, 255, 255));//белый 
    cout << "PRESS 'ENTER' TO START THE GAME" << endl;

    while (1)
    {
        if (KEY_ENTER && !pressed)
        {
            pressed = true;

            cout << "START AFTER...";
        }
        if (pressed)
        {
            cout << counter-- << "......";
            Sleep(1000);
        }
        if (!counter)
        {
            //очищаем экран
            system("cls");
            return;
        }
    }
}