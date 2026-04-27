#include <iostream>
#include <cstring>
#include <fstream> 
using namespace std;

/* 9 практика. Вариант 2. Определить структурный тип, описывающий гостиничный номер
(название гостиницы, номер, комфортность(люкс, полулюкс стандарт, эконом),
количество человек, стоимость, бытовые опции).
Заполнить структурный массив 20 - ю записями.
Переписать из исходного массива в другой массив, 
информацию только о тех гостиничных номерах, 
название гостиницы которых оканчивается на сочетание букв «plaza».
Затем новый массив отсортировать по возрастанию стоимости
(рационально переставлять все поля структуры разом).
Вывести все данные по конкретному номеру.
Вывести 3 самых дешевых номера и их бытовые опции.
Реализовать функцию изменения данных конкретного номера.
В отдельный массив поместить все номера, имеющие окна на море.
Реализовать вывод отфильтрованных данных в виде оберточной функции.*/
enum RoomClass { Suite, JuniorSuite, Standard, Economy };

/*Определить структурный тип, описывающий гостиничный номер
(название гостиницы, номер, комфортность(люкс, полулюкс стандарт, эконом),
количество человек, стоимость, бытовые опции).*/
struct Options
{
    bool Microwave;
    bool Dishwasher;
    bool Fridge;
    bool SeaView;
    bool Toaster;
};

struct Room
{
    char HotelName[30];
    int RoomNumber;
    RoomClass Class;
    int Persons;
    float Price;
    Options Opt;
};

//Заполнить структурный массив 20 - ю записями.
Room* init()
{
    Room* rooms = new Room[20];

    rooms[0] = { "Holiday Plaza",101,Economy,2,2500,{1,0,1,0,0} };
    rooms[1] = { "Ocean Plaza",102,Suite,3,9000,{1,1,1,1,1} };
    rooms[2] = { "Sea Breeze",103,Standard,2,4200,{0,0,1,1,0} };
    rooms[3] = { "Sun Plaza",104,JuniorSuite,2,6100,{1,0,1,0,1} };
    rooms[4] = { "Green Hotel",105,Economy,1,2000,{0,0,0,0,0} };
    rooms[5] = { "Blue Plaza",106,Standard,2,4700,{1,0,1,1,0} };
    rooms[6] = { "Royal Inn",107,Suite,4,11000,{1,1,1,1,1} };
    rooms[7] = { "Sky Plaza",108,Economy,2,3000,{0,0,1,0,0} };
    rooms[8] = { "Dream House",109,Standard,3,5300,{1,0,1,0,1} };
    rooms[9] = { "Palm Plaza",110,JuniorSuite,2,6500,{1,1,1,1,0} };

    rooms[10] = { "Star Hotel",111,Economy,2,2300,{0,0,0,0,0} };
    rooms[11] = { "Wave Plaza",112,Suite,3,9800,{1,1,1,1,1} };
    rooms[12] = { "Silver Inn",113,Standard,2,4100,{1,0,1,0,0} };
    rooms[13] = { "Moon Plaza",114,Economy,1,2700,{0,0,1,0,0} };
    rooms[14] = { "Gold Plaza",115,Standard,2,4900,{1,0,1,1,0} };
    rooms[15] = { "Coast Hotel",116,JuniorSuite,2,7000,{1,1,1,1,1} };
    rooms[16] = { "River Plaza",117,Economy,2,2800,{0,0,0,0,0} };
    rooms[17] = { "Grand Plaza",118,Suite,4,12000,{1,1,1,1,1} };
    rooms[18] = { "City Hotel",119,Standard,2,3900,{1,0,1,0,0} };
    rooms[19] = { "Marine Plaza",120,JuniorSuite,3,7600,{1,1,1,1,1} };

    return rooms;
}

void printClass(RoomClass c)
{
    switch (c)
    {
    case Suite: cout << "Люкс"; break;
    case JuniorSuite: cout << "Полулюкс"; break;
    case Standard: cout << "Стандарт"; break;
    case Economy: cout << "Эконом"; break;
    }
}

void printRoom(Room r)
{
    cout << "Гостиница: " << r.HotelName << endl;
    cout << "Номер: " << r.RoomNumber << endl;
    cout << "Класс: ";
    printClass(r.Class);
    cout << endl;

    cout << "Количество гостей: " << r.Persons << endl;
    cout << "Цена: " << r.Price << endl;

    cout << "Опции: ";
    if (r.Opt.Microwave) cout << "Микроволновка ";
    if (r.Opt.Dishwasher) cout << "Посудомойка ";
    if (r.Opt.Fridge) cout << "Холодильник ";
    if (r.Opt.SeaView) cout << "Вид На Море ";
    if (r.Opt.Toaster) cout << "Тостер ";

    cout << endl;
    cout << "------------------------" << endl;
}

//Реализовать вывод отфильтрованных данных в виде оберточной функции.
void printArray(Room arr[], int size)
{
    for (int i = 0; i < size; i++)
        printRoom(arr[i]);
}

bool endsWithPlaza(const char* name)
{
    int len = strlen(name);

    if (len < 5)
        return false;

    return strcmp(name + len - 5, "Plaza") == 0 || strcmp(name + len - 5, "plaza") == 0;
}

/*Переписать из исходного массива в другой массив, 
информацию только о тех гостиничных номерах, 
название гостиницы которых оканчивается на сочетание букв «plaza».*/
int filterPlaza(Room source[], Room dest[], int size)
{
    int k = 0;
    for (int i = 0; i < size; i++)
    {
        if (endsWithPlaza(source[i].HotelName))
        {
            dest[k] = source[i];
            k++;
        }
    }

    return k;
}

/*Затем новый массив отсортировать по возрастанию стоимости
(рационально переставлять все поля структуры разом).*/

void bubbleSort(Room arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = size -1; j >= i; j--)
        {
            if (arr[j-1].Price > arr[j].Price)
            {
                Room t = arr[j-1];
                arr[j-1] = arr[j];
                arr[j] = t;
            }
        }
    }
}

//Вывести все данные по конкретному номеру.
void findRoom(Room arr[], int size, int num)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i].RoomNumber == num)
        {
            printRoom(arr[i]);
            return;
        }
    }

    cout << "Номер не найден." << endl;
}

//Вывести 3 самых дешевых номера и их бытовые опции.
void cheapestThree(Room arr[], int size)
{
    bubbleSort(arr, size);

    cout << "3 самых дешевых номера:" << endl;

    for (int i = 0; i < 3; i++)
        printRoom(arr[i]);
}

//Реализовать функцию изменения данных конкретного номера.
void editRoom(Room arr[], int size, int num)
{
    for (int i = 0; i < size; i++)
    {
        if (arr[i].RoomNumber == num)
        {
            arr[i].Price = 9990;
            arr[i].Persons = 5;

            cout << "Данные изменены." << endl;
            return;
        }
    }
}

//В отдельный массив поместить все номера, имеющие окна на море.
int seaRooms(Room source[], Room dest[], int size)
{
    int k = 0;

    for (int i = 0; i < size; i++)
    {
        if (source[i].Opt.SeaView)
        {
            dest[k] = source[i];
            k++;
        }
    }

    return k;
}


//10 Практика 1 задание

void createFileFromRooms(Room* rooms, int size)
{
    ofstream fout("myfile.txt");
        for (int i = 0; i < size; i++)
    {
        fout << rooms[i].HotelName << " "
            << rooms[i].Price << endl;
    }
    fout.close();
}

void readPrices(Room* rooms, int size)
{
    ifstream fin;
    fin.open("myfile.txt");

    if (fin.is_open()){
        int i = 0;

        while (!fin.eof() && i < size){
            fin >> rooms[i].Price;
            cout << rooms[i].HotelName << " " << rooms[i].Price << endl;
            i++;
        }
        fin.close();
        cout << "Данные считаны\n";
    }
    else
    {
        cout << "Не удалось открыть файл\n";
    }
}

//10 2.2

void writeBinRooms(Room* rooms, int size, const char* filename)
{
    ofstream out(filename, ios::binary | ios::out);

    if (!out.is_open())
    {
        cout << "Не удалось открыть файл\n";
        return;
    }

    out.write((char*)rooms, sizeof(Room) * size);

    out.close();

    cout << "Запись в бинарный файл выполнена\n";
}

//10 2.1

void readBinRooms(Room* rooms, int size, const char* filename)
{
    ifstream in(filename, ios::binary | ios::in);

    if (!in.is_open())
    {
        cout << "Не удалось открыть файл\n";
        return;
    }

    in.read((char*)rooms, sizeof(Room) * size);

    in.close();

    cout << "Чтение из бинарного файла выполнено\n";
}

int main()
{
    setlocale(LC_ALL, "");

    //9 ПРАКТИКА 2 ВАРИАНТ

    const int N = 20;

    Room* rooms = init();

    Room* plaza = new Room[N];
    int plazaCount = filterPlaza(rooms, plaza, N);

    bubbleSort(plaza, plazaCount);

    cout << "Гостиницы Plaza:" << endl << endl;
    printArray(plaza, plazaCount);

    cout << endl << "Конкретный номер 110:" << endl << endl;;
    findRoom(rooms, N, 110);

    cout << endl;
    cheapestThree(rooms, N);
    cout << endl << endl;

    cout << endl << "Изменение номера 105:" << endl << endl;;
    editRoom(rooms, N, 105);
    findRoom(rooms, N, 105);

    Room* sea = new Room[N];
    int seaCount = seaRooms(rooms, sea, N);

    cout << endl << "Номера с окнами на море:" << endl << endl;;
    printArray(sea, seaCount);

    //10 Практика
    //1. текстовый файл
    createFileFromRooms(rooms, N);
    cout << "Чтение цен из файла:" << endl;
    readPrices(rooms, N);
    //2.2
    cout << "Запись в бинарный файл:" << endl;
    writeBinRooms(rooms, N, "rooms.bin");
    //2.1
    Room* loaded = new Room[N];
    cout << "Чтение из бинарного файла:" << endl;
    readBinRooms(loaded, N, "rooms.bin");

    delete[] rooms;
    delete[] plaza;
    delete[] sea;
    delete[] loaded;

    return 0;
}