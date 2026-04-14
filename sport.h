#ifndef SPORT_H
#define SPORT_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include "fileio.h"

using namespace std;

namespace PRETTY {
const string BLINKING_TEXT = "\033[5m";
const string BOLD_TEXT = "\033[4m";
const string DEFAULT = "\033[0m";
const string LIGHT_BLUE = "\033[38;2;150;200;235m";
const string AQUA = "\033[38;2;70;160;200m";
const string RED = "\033[38;2;255;100;150m";
const string GOLD = "\033[38;2;255;215;0m";
const string LIGHT_RED = "\033[38;2;250;100;100m";
};


struct Schedule{
    string TeamName1;
    string TeamName2;
    int date;
    Schedule(){};
};
ostream& operator<<(ostream&, const vector<Schedule>&);

struct LeaderPoints{
    string TeamName;
    int Score;
    LeaderPoints(){};
    LeaderPoints(const string& name){
        TeamName = name;
        Score = -1;
    };
};
ostream& operator<<(ostream&, const vector<LeaderPoints>&);


struct MeetMatch {
    string NameOfSport;
    string TeamName1;
    string TeamName2;
    int date;
    int scoreFT;
    int scoreST;
    MeetMatch(){
        scoreFT = -1;
        scoreST = -1;
    };
    MeetMatch& operator=(const MeetMatch&);
};
ostream& operator<<(ostream&, const MeetMatch&);


class Sport
{
    Fileio* file_io;
    vector<MeetMatch> all_games;
public:

    //конструкторы
    Sport(){
        file_io = new Fileio_text;
    };

    Sport(const Sport& n){
        all_games = n.all_games;
        file_io = n.file_io;
    };

    ~Sport(){
        delete file_io;
    };


    //работа с созданием и сохранением базы
    void create_data_base_ByFile(const string&); //забирать данные из файла
    void save_to_file(const string&);//сохранение в файл

    void AddGames(int, MeetMatch&);// добавление матча
    void RemoveGame(int, string&);//удаление матча
    void EditGame(string&, int); // редактирование матча (название спорта, дата)

    //расписание игр по виду спорта
    vector<Schedule> SearchGames(string&); //большая функция поиска

    //список 3 команд-лидеров в дисциплине
    vector<LeaderPoints> ThreeLeaders(string&); //большая функция


    //список лидеров прошлого года
    vector<LeaderPoints> LastLeaders(string&);

    //операторы и служебные штуки
    Sport& operator=(const Sport&);
    friend ostream& operator<<(ostream&, Sport&);
    void save_fileio(const string&);
    void load_fileio(const string&);

    void Add_match_inThe_end(const MeetMatch& tmp){all_games.push_back(tmp);}
    void print_in_file(ostream& out, const Sport& n);
    bool ValidMatchDate(const MeetMatch&);
    bool ValidMatchScore(const MeetMatch&);
    bool SmthEmpty(const MeetMatch&);
    bool FullValidCheck(const MeetMatch&);

    int CalcucationOfPoints(string&, const string&); //вид спорта, название команды
    int PrettyDateInput();
    void SetCryptoMode_on(bool c){
        if (file_io != nullptr) delete file_io;
        if (c) file_io = new Fileio_crypt;
        else file_io = new Fileio_text;
    };
};

#endif // SPORT_H
