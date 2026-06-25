#pragma once
class Location
{
protected:
    int X;
    int Y;
public:
    Location(int InitX, int InitY);
    ~Location();
    int GetX();//получить кординату Х
    void SetX(int NewX);//установить кординату Х
    int GetY();//получить координату У
    void SetY(int NewY);//установить координату У 
};//Location


class Point :public Location
{
private:
    bool Visible;
protected:
    int Speed;//скорость движения объекта
    int Id;//Id объекта
    int HP;//очки здоровья объекта
    int CollisionUp;//граница сверху от координат объекта
    int CollisionDown;//граница синзу от координат объекта
    int CollisionLeft;//граница слева от координат объекта
    int CollisionRight;//граница справа от координат объекта

    bool CollisionEnabled;//включена коллизия или нет
public:
    Point(int InitX, int InitY);
    ~Point();
    int GetCollisionUp();                        //получить границу сверху от координат объекта
    void SetCollisionUp(int NewCollisionUp);   //установить границу сверху от координат объекта

    int GetCollisionDown();                      //получить границу снизу от координат объекта 
    void SetCollisionDown(int NewCollisionDown);//установить границу снизу от координат объекта

    int GetCollisionRight();                     //получить границу справа от координат объекта
    void SetCollisionRight(int NewCollisionRight);//установить границу сверху от координат объекта

    int GetCollisionLeft();                      //получить границу слева от координат объекта
    void SetCollisionLeft(int NewCollisionLeft);//установить границу слева от координат объекта

    bool GetCollisionEnabled();                  //получить значение флага коллизии
    void SetCollisionEnabled(bool NewCollisionEnabled);//установить значение флага в коллизии

    int GetId();//получить id объекта

    int GetSpeed();//получить скорость
    void SetSpeed(int NewSpeed);//установить скорость

    int GetHP();//получить кол-во очков здоровья
    void SetHP(int NewHP);//установить кол-во очков здоровья

    virtual void Show();//показать фигуру
    virtual void Hide();//спрятать фигуру
    void MoveTo(int NewX, int NewY);//переместить фигуру в координату
    void Drag(int Step);//двигать фигуру по нажаию клавиш
};//Point

// АБСТРАКТНЫЙ БАЗОВЫЙ КЛАСС---------------------
class TransportVehicle :public Point
{
protected: 
    int FrontWheelRaduis;
    int RearWheelRaduis;
public:
    virtual void Body() = 0;
    virtual void Roof() = 0;
    virtual void Wheels() = 0;
    virtual void Lights() = 0;
    TransportVehicle(int InitX, int InitY);
};
//---------------------------------------------
//ИНТЕРФЕЙС ДЛЯ КОНФЛИКТНЫХ ОБЪЕКТОВ-----------
class Conflict :public Point
{
public:
    Conflict(int InitX, int InitY);
    virtual void Show() = 0;//показать фигуру
    virtual void Hide() = 0;//спрятать фигуру
};
//---------------------------------------------

class Road :public Point
{
    bool Visible;
public:
    Road(int InitX, int InitY);
    ~Road();
    virtual void Show();//показать фигуру
    virtual void Hide();//спрятать фигуру
};

class SportCar :public TransportVehicle
{
private:
    bool Visible;
public:
    SportCar(int InitX, int InitY);
    ~SportCar();
    virtual void Body();
    virtual void Roof();
    virtual void Wheels();
    virtual void Lights();

    void Show();//показать фигуру
    void Hide();//спрятать фигуру
};


class Car :public TransportVehicle
{
private:
    bool Visible;
public:
    Car(int InitX, int InitY);
    ~Car();
    virtual void Body();
    virtual void Roof();
    virtual void Wheels();
    virtual void Lights();

    void Show();//показать фигуру
    void Hide();//спрятать фигуру
};//Car


class FelonCar :public Car
{
private:
    bool Visible;
public:
    FelonCar(int InitX, int InitY);
    ~FelonCar();
    void Show();//показать фигуру
    void Hide();//спрятать фигуру
};


class FrontBrokenCar :public Car
{
private:
    bool Visible;
public:
    FrontBrokenCar(int InitX, int InitY);
    ~FrontBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Lights();
};//FrontBrokenCar


class RearBrokenCar :public Car
{
private:
    bool Visible;
public:
    RearBrokenCar(int InitX, int InitY);
    ~RearBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Lights();
};//RearBrokenCar


class RoofBrokenCar :public Car
{
private:
    bool Visible;
public:
    RoofBrokenCar(int InitX, int InitY);
    ~RoofBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Lights();
};//RoofBrokenCar


class WheelBrokenCar :public Car
{
private:
    bool Visible;
public:
    WheelBrokenCar(int InitX, int InitY);
    ~WheelBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Wheels();
    virtual void Lights();
};//WheelBrokenCar


class WheelFrontBrokenCar :public FrontBrokenCar
{
private:
    bool Visible;
public:
    WheelFrontBrokenCar(int InitX, int InitY);
    ~WheelFrontBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Wheels();
    virtual void Lights();
};//WheelFrontBrokenCar


class WheelRearBrokenCar :public RearBrokenCar
{
private:
    bool Visible;
public:
    WheelRearBrokenCar(int InitX, int InitY);
    ~WheelRearBrokenCar();
    virtual void Body();
    virtual void Roof();
    virtual void Wheels();
    virtual void Lights();
};//WheelRearBrokenCar

//КОНТРОЛЬНОЕ ЗАДАНИЕ------------
class WheelRoofBrokenCar :public RoofBrokenCar
{
private:
    bool Visible;
public:
    WheelRoofBrokenCar(int InitX, int InitY);
    ~WheelRoofBrokenCar();
    //virtual void Body();
    //virtual void Roof();
    virtual void Wheels();
   // virtual void Lights();

};//WheelRoofBrokenCar
//-------------------------------

class Stone :public Conflict
{
private:
    bool Visible;
public:
    Stone(int InitX, int InitY);
    ~Stone();
    virtual void Show();//показать фигуру
    virtual void Hide();//спрятать фигуру
};//Stone


class Hole :public Conflict
{
private:
    bool Visible;
public:
    Hole(int InitX, int InitY);
    ~Hole();
    virtual void Show();//показать фигуру
    virtual void Hide();//спрятать фигуру
};//Hole


class Tool :public Conflict
{
private:
    bool Visible;
public:
    Tool(int InitX, int InitY);
    ~Tool();
    virtual void Show();//показать фигуру
    virtual void Hide();//спрятать фигуру
};//Tool


int CheckCollision(Point* Obj  //первый объект
    , Point* ConflictObj);//второй объект

void ShowGameOver(int Score);

void GenerateRandomPosition(int& X, int& Y);

void StartGame();
//end Classes.h