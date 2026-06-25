/******************************************************************
* О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
*-----------------------------------------------------------------*
* Project Type  : QT Console Application                          *
* Project Name  : PRINCIPES_ООП\                                  *
* File Name     : main.cpp                                        *
* Language      : C++ QT ver. 5.12.2 Qt Creator 4.8.2.            *
* Programmer(s) : Ванюшкин А.С.                                   *
* Modified By   : Ванюшкин А.С.                                   *
* Created       : 12/10/25                                        *
* Last Revision : 12/10/25                                        *
* Comment(s)    : ЗАГОТОВКА ДЛЯ РАБОТЫ В КОНСОЛЬНОМ ОКНЕ          *
*                                                                 *
******************************************************************/

#include <windows.h>
#include <iostream>
#include <string>
#include "Classes.h"
using namespace std;           // Пространство имен std


//макрос для определения кода нажатой клавиши
#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)

/****************************************************************/
/*Г Л О Б А Л Ь Н Ы Е  К О Н С Т А Н Т Ы  И  П Е Р Е М Е Н Н Ы Е*/
/****************************************************************/

HDC hdc;// Объявим контекст устройства
// Контекст устройства это структура, содержащая
// описание видеокарты на вашем компьютере
// и всех необходимых графических элементов



/****************************************************************/
/*             О С Н О В Н А Я    П Р О Г Р А М М А             */
/****************************************************************/
int main()
{

    //===============================================================
    //Н А Ч А Л О  П Е Р Е М Е Н Н Ы Е  Д Л Я  П Р И М Е Р А 

    //объявление и инициализация переменных
    int x0 = 1300;	//стартовые координаты МАШИНЫ игрока
    int y0 = 300;

    int newX;       //для хранения координат при смене машины
    int newY;

    int sportX = 50;//для спорткара
    int sportY = 300;

    int carX = -500;//для конфликтной машины
    int carY = 700;

    int felonX = -2500;//для преступника
    int felonY = 800;

    int stoneX = 800;//координаты камня
    int stoneY = 800;

    int toolX = -1700;//координаты инструмента
    int toolY = 300;

    int holeX = 700;//координаты ямы
    int holeY = 450;

    int roadX = -1920;
    int roadY = 500;

    int collisionId;//для определения конфликтного объекта
    //2 - камень
    //3 - инструмент
    //4 - яма
    int carId;//для определения машины
    int side;//для определения стороны столкновения
    //2 - спереди
    //3 - сзади
    //4 - сверху
    int carAsIndex;//для преобразования Id машины в индекс для матрицы

    int stateMatrixBias = 2;//смещение для обращения по индексам к матрице переходов
    // 2 т.к. нумерация confId и collisionId начинается с 2!!!

    int currentHP;//очки здоровья
    int score = 0;//счет
    int noDamageWindow;//кол-во отрисовок, где не будет обрабатываться урон после столкновения
    int newSpeed;//для хранения скорости

    //	К О Н Е Ц  П Е Р Е М Е Н Н Ы Е  Д Л Я  П Р И М Е Р А 
    //===============================================================
        //получим дескриптор консольного окна
    HWND hwnd = GetConsoleWindow();
    //HPEN PenW = CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
    //HBRUSH WhiteBrush = CreateSolidBrush(RGB(255, 255, 255)); // Белая заливка  
    //если дескриптор НЕ существует
    if (hwnd == NULL)
    {
        cout << "Console Window Descriptor NOT FOUND !\n";
        return 1; //ERROR
    }//if

    //дескриптор существует

    //получим контекст устройства для консольного окна
    hdc = GetWindowDC(hwnd);

    //если контекст НЕ существует
    if (hdc == 0)
    {
        cout << "Handle Device Context NOT FOUND !\n";
        return 2; //ERROR
    }//if

   //контекст существует - можем работать
   //===============================================================
   //	М Е С Т О    В С Т А В К И - Р А Б О Т А  С  К Л А С С О М
    Car Acar(x0, y0);
    FrontBrokenCar FBcar(x0, y0);
    RearBrokenCar RBсar(x0, y0);
    RoofBrokenCar RfBсar(x0, y0);
    WheelBrokenCar WBсar(x0, y0);

    WheelFrontBrokenCar WFBcar(x0, y0);
    WheelRearBrokenCar WRBсar(x0, y0);
    WheelRoofBrokenCar WRfBсar(x0, y0);

    Stone Astone(stoneX, stoneY);
    Tool Atool(toolX, toolY);
    Hole Ahole(holeX, holeY);
    SportCar SPcar(sportX, sportY);
    Car Bcar(carX, carY);
    FelonCar Felon(felonX, felonY);

    Road Aroad(roadX, roadY);

    Point* Body;//указатель на базовый класс
    Point* ConfBody;

    //Матрица переходов по индексам
    //1-ый индекс - текущее состояние
    //2-й индекс - сторона, которой столкнулись
    //3-й индекс - объект, с которым столкнулись
    /*МАТРИЦА ДЛЯ ИНДЕКСОВ
    Point* Matrix[8][3][3] = {
        {{12, 11, 15},//для 11
         {13, 11, 15},
         {14, 11, 15}},

        {{12, 11, 125},//для 12
         {12, 11, 125},
         {12, 11, 125}},

        {{13, 11, 135},//для 13
         {13, 11, 135},
         {13, 11, 135}},

        {{14, 11, 145},//для 14
         {14, 11, 145},
         {14, 11, 145}},

        {{125, 11, 15},//для 15
         {135, 11, 15},
         {145, 11, 15}},

        {{125, 11, 125},//для 125
         {125, 11, 125},
         {125, 11, 125}},

        {{135, 11, 135},//для 135
         {135, 11, 135},
         {135, 11, 135}},

        {{145, 11, 145},//для 145
         {145, 11, 145},
         {145, 11, 145}},
    };*/

    Point* Matrix[8][3][3] = {
    {{&FBcar, &Acar, &WBсar},//для &Acar
     {&RBсar, &Acar, &Acar},//WBсar
     {&RfBсar, &Acar, &Acar}},

    {{&FBcar, &Acar, &WFBcar},//для &FBcar
     {&FBcar, &Acar, &WFBcar},
     {&FBcar, &Acar, &WFBcar}},

    {{&RBсar, &Acar, &WRBсar},//для &RBсar
     {&RBсar, &Acar, &WRBсar},
     {&RBсar, &Acar, &WRBсar}},

    {{&RfBсar, &Acar, &WRfBсar},//для &RfBсar
     {&RfBсar, &Acar, &WRfBсar},
     {&RfBсar, &Acar, &WRfBсar}},

    {{&WFBcar, &Acar, &WBсar},//для &WBсar
     {&WRBсar, &Acar, &WBсar},
     {&WRfBсar, &Acar, &WBсar}},

    {{&WFBcar, &Acar, &WFBcar},//для &WFBcar
     {&WFBcar, &Acar, &WFBcar},
     {&WFBcar, &Acar, &WFBcar}},

    {{&WRBсar, &Acar, &WRBсar},//для &WRBсar
     {&WRBсar, &Acar, &WRBсar},
     {&WRBсar, &Acar, &WRBсar}},

    {{&WRfBсar, &Acar, &WRfBсar},//для &WRfBсar
     {&WRfBсar, &Acar, &WRfBсar},
     {&WRfBсar, &Acar, &WRfBсar}},
    };

    carId = 11;//целая машина
    Body = &Acar;
    ConfBody = NULL;//&Astone;
    //PrevConfBody = NULL;

    noDamageWindow = 0;
    currentHP = 3;
    StartGame();
    while (currentHP > 0) {
        Sleep(25);
        srand(GetTickCount64());//инициализация генератора случайных чисел
        noDamageWindow--;
        if (noDamageWindow < 0) {
            noDamageWindow = 0;
        }
        Aroad.MoveTo(roadX, roadY);
        SPcar.MoveTo(sportX, sportY);
        Astone.MoveTo(stoneX, stoneY);
        Bcar.MoveTo(carX, carY);
        Atool.MoveTo(toolX, toolY);
        Ahole.MoveTo(holeX, holeY);
        Felon.MoveTo(felonX, felonY);
        //для удаления места с очками здоровья
        //SelectObject(hdc, PenW);
        //SelectObject(hdc, WhiteBrush);
        //Rectangle(hdc, Body->GetX() + 190, Body->GetY() + 120,
            //Body->GetX() + 250, Body->GetY() + 70);
        //------------------------------------
        Body->Drag(10);

        collisionId = -1;
        side = 0;//если ничем не столкнулись

        roadX += Body->GetSpeed();
        sportX += (Body->GetSpeed() - SPcar.GetSpeed());
        stoneX += Body->GetSpeed();
        carX += (Body->GetSpeed() - Bcar.GetSpeed());
        toolX += Body->GetSpeed();
        holeX += Body->GetSpeed();
        felonX += (Body->GetSpeed() - Felon.GetSpeed());
        //тестовое движение машины
        if (roadX >= 0)
        {
            roadX = -1920;
        }
        if (sportX >= 1920)
        {
            GenerateRandomPosition(sportX, sportY);
        }
        if (stoneX >= 1920)
        {
            GenerateRandomPosition(stoneX, stoneY);
            //stoneX = -1000;
        }
        if (carX > 1920)
        {
            GenerateRandomPosition(carX, carY);
        }
        if (toolX >= 1920)
        {
            GenerateRandomPosition(toolX, toolY);
        }
        if (holeX >= 1920)
        {
            GenerateRandomPosition(holeX, holeY);
        }
        if (felonX >= 3840)
        {
            GenerateRandomPosition(felonX, felonY);
        }

        //проверка на контакт с камнем
        if ((CheckCollision(Body, &Astone) != 0) && ((noDamageWindow == 0)||(ConfBody != &Astone)))
        {
            collisionId = Astone.GetId();
            side = CheckCollision(Body, &Astone);
            ConfBody = &Astone;
            currentHP -= 2;
        }
        //проверка на контакт с инструментом
        if ((CheckCollision(Body, &Atool) != 0)&& ((noDamageWindow == 0) || (ConfBody != &Atool)))
        {
            collisionId = Atool.GetId();
            side = CheckCollision(Body, &Atool);
            ConfBody = &Atool;
            currentHP = 3;//вернули всё кол-во очков здоровья
        }
        //проверка на контакт с ямой
        if ((CheckCollision(Body, &Ahole) != 0) && ((noDamageWindow == 0) || (ConfBody != &Ahole)))
        {
            collisionId = Ahole.GetId();
            side = CheckCollision(Body, &Ahole);
            ConfBody = &Ahole;
            currentHP --;
        }
        //проверка на контакт со спорткаром
        if ((CheckCollision(Body, &SPcar) != 0) && ((noDamageWindow == 0) || (ConfBody != &SPcar)))
        {
            collisionId = 2;//приравниваем к столкновению с камнем по эффекту на внешний вид
            side = CheckCollision(Body, &SPcar);
            ConfBody = &SPcar;
            currentHP = 0;
        }
        //проверка на контакт с конфликтной машиной
        if ((CheckCollision(Body, &Bcar) != 0) && ((noDamageWindow == 0) || (ConfBody != &Bcar)))
        {
            collisionId = 2;//приравниваем к столкновению с камнем по эффекту на внешний вид
            side = CheckCollision(Body, &Bcar);
            ConfBody = &Bcar;
            currentHP = 0;
        }
        //проверка на контакт с премтупником
        if ((CheckCollision(Body, &Felon) != 0) && ((noDamageWindow == 0) || (ConfBody != &Felon)))
        {
            collisionId = 2;//приравниваем к столкновению с камнем по эффекту на внешний вид
            side = CheckCollision(Body, &Felon);
            ConfBody = &Felon;
            score += 21;
            //ОЧКИ ЗДОРОВЬЯ НЕ МЕНЯЮТСЯ
        }
        if ((collisionId == -1)&&(side == 0))//если нет изменения
        {
            Body->Show();
            score++;
            TextOutW(hdc, Body->GetX() + 200, Body->GetY() + 30, L"HP:", 3);
            TextOutW(hdc, Body->GetX() + 200, Body->GetY() + 50,
                to_wstring(currentHP).c_str(), to_wstring(currentHP).length());
            continue;
        }     

        //преобразование Id машины в индекс
        switch (carId)
        {
        case 11:
            carAsIndex = 0;
            break;
        case 12:
            carAsIndex = 1;
            break;
        case 13:
            carAsIndex = 2;
            break;
        case 14:
            carAsIndex = 3;
            break;
        case 15:
            carAsIndex = 4;
            break;
        case 125:
            carAsIndex = 5;
            break;
        case 135:
            carAsIndex = 6;
            break;
        case 145:
            carAsIndex = 7;
            break;
        }//switch на вид активной машины

        newX = Body->GetX();
        newY = Body->GetY();
        newSpeed = Body->GetSpeed();
        Body->Hide();
        Body = Matrix[carAsIndex][side - stateMatrixBias][collisionId - stateMatrixBias];
        Body->SetSpeed(newSpeed);
        Body->MoveTo(newX, newY);
        carId = Body->GetId();
        noDamageWindow = 600 / Body->GetSpeed() + 10; 
        
    }
    Sleep(500);
    score /= 10;
    while (1) {
        ShowGameOver(score);
        Sleep(1000);
    }
    //	К О Н Е Ц     В С Т А В К И
    //===============================================================
    return 0;
}//end main()

//end main.cpp
