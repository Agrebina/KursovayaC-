#include <iostream>
#include "sport.h"
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

using namespace std;

void ANSI_Support(){
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

void setCursorPosition(int x, int y) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, coord);
};

int PrettyMenu(const vector<string>& items, int startX = 10, int startY = 3){
    unsigned int selected = 0;
    const int menuWidth = 30;

    while(true) {
        // Отрисовка меню
        for (unsigned int i = 0; i < items.size(); ++i) {
            setCursorPosition(startX, startY + i);
            if (i == selected) {
                cout << PRETTY::AQUA << PRETTY::BOLD_TEXT << " " << items[i]
                        << string(menuWidth - items[i].length(), ' ') << PRETTY::DEFAULT;
            } else {
                cout << "  " << items[i]
                        << string(menuWidth - items[i].length(), ' ');
            }
        }

        // Обработка ввода
        int key = _getch();
        if (key == 224) { // Специальные клавиши
            key = _getch();
            if (key == 72 && selected > 0) { // Стрелка вверх
                selected--;
            } else if (key == 80 && selected < items.size() - 1) { // Стрелка вниз
                selected++;
            }
        } else if (key == 13) { // Enter
            return selected;
        } else if (key == 27) { // Escape
            return -1;
        }
    }
}


int main()
{
    Sport Matches_base;
    MeetMatch match;
    int d;
    string s;
    string t;

    ANSI_Support();

    while(true){
        system("cls");
        cout << "\t\t\t\t\t\t   NAGORNAYA SOFIA BISO-01-24" << endl
             << PRETTY::BLINKING_TEXT << "\t\t\t\t\t\t" << PRETTY::AQUA
             << "======" << PRETTY::DEFAULT << "SPORT DATABASE MENU"
             << PRETTY::AQUA << PRETTY::BLINKING_TEXT << "=======" << PRETTY::DEFAULT << endl << endl;

        vector<string> menu = {
            "Load database",        //0
            "Check file database",  //1
            "Add Match",            //2
            "Delete match",         //3
            "Edit match",           //4
            "Schedule of games",    //5
            "3 leaders of 2025",    //6
            "Champion of 2024",     //7
            "Set crypto mode on",   //8
            "Set crypto mode off",  //9
            "Save database",        //10
            "Exit"                  //11
        };

        const int menuX = 50;
        const int menuY = 5;

        int c = PrettyMenu(menu, menuX, menuY);
        switch(c){

        case 0: {
            string file_name;
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                 << PRETTY::DEFAULT << "Input standard file name (Base_of_matches.txt) or "
                                       "if you already encrypted file," << endl << "input the name of file, where it's stored in"
                                       " encrypted form: " << PRETTY::DEFAULT;
            cin >> file_name;
            Matches_base.load_fileio(file_name);
            system("pause");
            break;
        }

        case 1: {
            system("cls");
            cout << Matches_base << endl;
            system("pause");
            break;

        }
        case 2: {
            system("cls");
            int n;
            string tmp;
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "ADDING A NEW MATCH"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"<< endl;
            cout << "--"<< PRETTY::DEFAULT << "How many matches you want to add?: ";
            while (true){
                cin >> tmp;
                try {
                    n = stoi(tmp);
                    if (n > 0) {
                        Matches_base.AddGames(n, match);
                        system("pause");
                        break;
                    }
                }
                catch (exception& e) {
                    cout << PRETTY::RED << PRETTY::BLINKING_TEXT << endl << "!" << PRETTY::DEFAULT
                         << "It is not a number, please try again... : ";
                }
            }
            system("pause");
            break;
        }
        case 3: {
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "DELETING A MATCH"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"<< endl;
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT << "Match on what date are you going to delete? ";
            d = Matches_base.PrettyDateInput();
            cout <<PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT << "Enter the sport of the match being deleted: ";
            cin >> s;
            Matches_base.RemoveGame(d, s);
            system("pause");
            break;
        }
        case 4: {
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "EDITING A MATCH"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"<< endl;

            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT <<"What kind of sport do you want to edit a match in?: ";
            cin >> s;
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT <<"What date is the match scheduled for?: ";
            d = Matches_base.PrettyDateInput();
            Matches_base.EditGame(s, d);
            system("pause");
            break;
        }
        case 5: {
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT <<"Enter the name of the sport whose schedule you want to see: ";
            cin >> s;
            vector<Schedule> schedule = Matches_base.SearchGames(s);
            cout << schedule << endl;
            system("pause");
            break;
        }
        case 6: {
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================"<< PRETTY::DEFAULT
                 << "LEADERS OF THE 2025"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"<< PRETTY::DEFAULT << endl;
            cout <<PRETTY::RED << PRETTY::BLINKING_TEXT << "--"<< PRETTY::DEFAULT << "Enter the sport you want to see the leaders of: ";
            cin >> s;
            vector<LeaderPoints> leaders = Matches_base.ThreeLeaders(s);
            cout << leaders << endl;
            system("pause");
            break;
        }
        case 7: {
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "CHAMPIONS OF THE 2024"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"
                 << PRETTY::DEFAULT << endl;
            string v = "VOLLEYBALL";
            string b = "BASKETBALL";
            string f = "FOOTBALL";
            vector<LeaderPoints> last_leadersv = Matches_base.LastLeaders(v);
            vector<LeaderPoints> last_leadersb = Matches_base.LastLeaders(b);
            vector<LeaderPoints> last_leadersf = Matches_base.LastLeaders(f);
            cout << "\t\t\t\t\t" << PRETTY::GOLD << PRETTY::BLINKING_TEXT << PRETTY::BOLD_TEXT << v << PRETTY::DEFAULT
                 << " " << last_leadersv << endl
                 << "\t\t\t\t\t" << PRETTY::GOLD << PRETTY::BLINKING_TEXT << PRETTY::BOLD_TEXT << b << PRETTY::DEFAULT
                 << " " << last_leadersb << endl
                 << "\t\t\t\t\t" << PRETTY::GOLD << PRETTY::BLINKING_TEXT << PRETTY::BOLD_TEXT << f << PRETTY::DEFAULT
                 << " " << last_leadersf << endl;
            system("pause");
            break;
        }
        case 8:{
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "CRYPTO MODE ON"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================"<<PRETTY::DEFAULT << endl;
            Matches_base.SetCryptoMode_on(true);
            system("pause");
            break;
        }
        case 9:{
            system("cls");
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::DEFAULT
                 << "CRYPTO MODE OFF"<< PRETTY::RED << PRETTY::BLINKING_TEXT << "================" <<PRETTY::DEFAULT << endl;
            Matches_base.SetCryptoMode_on(false);
            system("pause");
            break;
        }
        case 10: {
            system("cls");
            string file_name;
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                 << PRETTY::DEFAULT << "Input file name for saving: ";
            cin >> file_name;
            Matches_base.save_fileio(file_name);
            system("pause");
            break;
        }
        case 11:{
            system("cls");
            cout << PRETTY::BLINKING_TEXT << PRETTY::AQUA << "\t\t\t\t\t\t\t====" << PRETTY::DEFAULT
                 << "Goodbye" << PRETTY::BLINKING_TEXT << PRETTY::AQUA << "====" << PRETTY::DEFAULT << endl;
            Sleep(1000);
            return 0;
        }
        }
    }
    return 0;
}
