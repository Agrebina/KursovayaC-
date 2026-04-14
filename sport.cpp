#include "sport.h"
ostream& operator<<(ostream& out, Sport& n) {

    out << PRETTY::AQUA << PRETTY::BLINKING_TEXT << "\t\t\t\t\t===================="
        << PRETTY::DEFAULT << "MATCHES DATABASE" << PRETTY::AQUA
        << PRETTY::BLINKING_TEXT << "====================" << endl << PRETTY::DEFAULT;
    out << endl;

    for (unsigned int i = 0; i<n.all_games.size(); i++) {
        int day = n.all_games[i].date / 1000000;
        int year = n.all_games[i].date % 10000;
        int month = (n.all_games[i].date / 10000) % 100;
        out << PRETTY::LIGHT_BLUE << "\t\t\t\t\t\t----" << PRETTY::DEFAULT << n.all_games[i].NameOfSport << " " << "Match ";
        out << PRETTY::DEFAULT << setfill('0') << setw(2) << day << "." << setfill('0') << setw(2)  << month << "."
            << year << PRETTY::LIGHT_BLUE << "----" << endl << PRETTY::DEFAULT;

        out << endl;

        out << "\t\t\t\t\t\t\t" << PRETTY::RED << n.all_games[i].TeamName1  << " " << PRETTY::DEFAULT <<  "vs"
            << " " << PRETTY::RED << n.all_games[i].TeamName2 << " ";
        out << PRETTY::GOLD << n.all_games[i].scoreFT << PRETTY::DEFAULT << ":" << PRETTY::GOLD << n.all_games[i].scoreST << endl;
        out << endl;
    }
    out << PRETTY::AQUA << PRETTY::BLINKING_TEXT << "\t\t\t\t\t========================================================" << endl;
    out << PRETTY::DEFAULT;
    return out;
}
ostream& operator<<(ostream& out, const vector<LeaderPoints>& n) {
    out << endl;
    int cnt = 1;
    for (auto& i : n) {
        cout << "\t\t\t\t\t" << PRETTY::GOLD << PRETTY::BLINKING_TEXT << PRETTY::BOLD_TEXT << cnt << PRETTY::DEFAULT << " ";
        cnt++;
        out << PRETTY::RED << i.TeamName << " ";
        out << PRETTY::DEFAULT << "\t" << "Total number of points: " << PRETTY::GOLD << i.Score << " ";
        out << PRETTY::DEFAULT;
        out << endl;
    }
    return out;
}

void Sport::print_in_file(ostream& out, const Sport& n){
    for (unsigned int i = 0; i<n.all_games.size(); i++) {
        out << n.all_games[i].NameOfSport << " ";
        out << n.all_games[i].TeamName1 << " " ;
        out << n.all_games[i].TeamName2 << " ";
        out << n.all_games[i].scoreFT << " ";
        out << n.all_games[i].scoreST << " ";
        out << n.all_games[i].date << endl;
    }
}

ostream& operator<<(ostream& out, const vector<Schedule>& n){
    out << endl;
    out << PRETTY::AQUA << PRETTY::BLINKING_TEXT << "\t\t\t\t\t================" << PRETTY::BLINKING_TEXT << PRETTY::DEFAULT
        << "SCHEDULE FOR 2025" << PRETTY::AQUA << PRETTY::BLINKING_TEXT << "================"
        << endl << PRETTY::DEFAULT;
    for (auto& i : n) {
        int day = i.date / 1000000;
        int year = i.date % 10000;
        int month = (i.date / 10000) % 100;
        out << PRETTY::RED << "\t\t\t\t\t\t" << i.TeamName1 << PRETTY::DEFAULT << " vs " << PRETTY::RED << i.TeamName2 << " ";
        out << PRETTY::DEFAULT << "\t" << setfill('0') << setw(2) << day << "." << setfill('0') << setw(2)  << month << "." << year << endl;
    }
    return out;
}
ostream& operator<<(ostream& out, const MeetMatch& m) {
    out << endl;
    int day = m.date / 1000000;
    int year = m.date % 10000;
    int month = (m.date / 10000) % 100;
    out << PRETTY::LIGHT_BLUE << "----" << PRETTY::DEFAULT << m.NameOfSport << " " << "Match ";
    out << PRETTY::DEFAULT << setfill('0') << setw(2) << day << "." << setfill('0') << setw(2)  << month << "."
        << year << PRETTY::LIGHT_BLUE << "----" << endl;

    out << endl;

    out << "\t" << PRETTY::RED << m.TeamName1  << " " << PRETTY::DEFAULT <<  "vs"
        << " " << PRETTY::RED << m.TeamName2 << " ";
    out << PRETTY::GOLD << m.scoreFT << PRETTY::DEFAULT << ":" << PRETTY::GOLD << m.scoreST << endl << PRETTY::DEFAULT;
    out << endl;

    return out;
}
Sport& Sport::operator=(const Sport & n) {
    all_games = n.all_games;
    return *this;
}

MeetMatch& MeetMatch::operator=(const MeetMatch& n){
    NameOfSport = n.NameOfSport;
    TeamName1 = n.TeamName1;
    TeamName2 = n.TeamName2;
    date = n.date;
    scoreFT = n.scoreFT;
    scoreST = n.scoreST;
    return *this;
}


int Sport::PrettyDateInput(){
    char Date[10];
    int index = 0;
    while (index < 10){
        char c = getch();
        if (c == 8 && index > 0) {
            index--;
            cout << "\b \b";
            continue;
        }
        if (isdigit(c)) {
            Date[index] = c;
            cout << c;
            index++;

            if ((index == 2) || (index == 5)){
                Date[index] = '.';
                cout << '.';
                index++;
            }
        }
    }
    cout << endl;
    int day = (Date[0] - '0')*10 + (Date[1] - '0');
    int month = (Date[3] - '0')*10 + (Date[4] - '0');
    int year = (Date[6] - '0')*1000 + (Date[7] - '0')*100 +
            (Date[8] - '0')*10 + (Date[9] - '0');
    int datte = day * 1000000 + month * 10000 + year;
    return datte;
}

void Sport::save_to_file(const string& f_name) {
    ofstream outf(f_name);
    if (!outf) {cerr << "Problem.. " << endl; return;}
    print_in_file(outf, *this);
    cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t===" << PRETTY::DEFAULT
         << "Database is successfully saved" <<PRETTY::BLINKING_TEXT << PRETTY::RED << "===" << PRETTY::DEFAULT << endl;
}


void Sport::save_fileio(const string& f_name){
    file_io->save_to_file(f_name,*this);
}

void Sport::load_fileio(const string& f_name){
    file_io->load_from_file(f_name,*this);
}

void Sport::create_data_base_ByFile(const string& f_name) {
    string str;
    ifstream inf(f_name);
    
    if (!inf) {
        cerr << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT << "Problems with file opening... "<< f_name << endl;
        return;
    }
    while (getline(inf, str)) {
        MeetMatch tmp_match;
        cout << "Reading: " << str << endl;
        stringstream ins(str);
        ins >> tmp_match.NameOfSport;
        transform(tmp_match.NameOfSport.begin(), tmp_match.NameOfSport.end(),
                  tmp_match.NameOfSport.begin(), ::toupper);
        ins >> tmp_match.TeamName1;
        ins >> tmp_match.TeamName2;
        ins >> tmp_match.scoreFT;
        ins >> tmp_match.scoreST;
        ins >> tmp_match.date;
        if (FullValidCheck(tmp_match) == true){
            all_games.push_back(tmp_match);
        }
    }
    cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "\t\t\t\t\t===" << PRETTY::DEFAULT
         << "Base is successfully loaded" <<PRETTY::BLINKING_TEXT << PRETTY::RED << "===" << PRETTY::DEFAULT << endl;
}

bool Sport::ValidMatchDate(const MeetMatch& match){
    
    int day = match.date / 1000000;
    int year = match.date % 10000;
    int month = (match.date / 10000) % 100;
    
    if (year < 1900 || year > 2030) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT << "Incorrect year (should be 1900-2030)" << endl;
        return false;
    }
    if (month < 1 || month > 12) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Incorrect month (should be 1-12)" << endl;
        return false;
    }
    if (day < 1 || day > 31) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Incorrect day (should be 1-31)" << endl;
        return false;
    }
    
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Invalid date for 30-day month" << endl;
        return false;
    }
    
    if (month == 2 && day > 28 && year % 4 != 0) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT  << "! " << PRETTY::DEFAULT <<  "Invalid date - it's not a leap year" << endl;
        return false;
    }
    
    tm tm = {};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    
    return mktime(&tm) != -1;
}


bool Sport::ValidMatchScore(const MeetMatch& match){
    int FScore = match.scoreFT;
    int SScore = match.scoreST;
    
    if ((FScore < 0) || (SScore < 0)) {
        cout  << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Score can't be negative" << endl;
        return false;
    }
    
    if (match.NameOfSport != "VOLLEYBALL"
            && match.NameOfSport != "FOOTBALL"
            && match.NameOfSport != "BASKETBALL") {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Unsupported sport" << endl;
        return false;
    }
    
    if (match.NameOfSport == "VOLLEYBALL"){
        if ((FScore == 3 && SScore == 0) || (FScore == 3 && SScore == 1) || (FScore == 3 && SScore == 2)
                || (FScore == 0 && SScore == 3) || (FScore == 1 && SScore == 3) || (FScore == 2 && SScore == 3)){
            return true;
        } else {
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Invalid volleyball score" << endl;
            return false;
        }
    }
    
    if (match.NameOfSport == "FOOTBALL") return true;
    
    
    if (match.NameOfSport == "BASKETBALL")  return true;

    return true;
}

bool Sport::SmthEmpty(const MeetMatch& match) {
    
    if (match.NameOfSport.empty()) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT << "Sport name is empty!" << endl;
        return false;
    }
    if (match.TeamName1.empty()) {
        cout << PRETTY::RED<< PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "First team name is empty!" << endl;
        return false;
    }
    if (match.TeamName2.empty()) {
        cout << PRETTY::RED<< PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Second Team name is empty!" << endl;
        return false;
    }
    if (match.date == 0) {
        cout << PRETTY::RED<< PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Date is not set!" << endl;
        return false;
    }
    if (match.scoreFT == -1) {
        cout << PRETTY::RED<< PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "First team has no score!" << endl;
        return false;
    }
    if (match.scoreST == -1) {
        cout << PRETTY::RED<< PRETTY::BLINKING_TEXT << "! " << PRETTY::DEFAULT <<  "Second team has no score!" << endl;
        return false;
    }
    return true;
}


bool Sport::FullValidCheck(const MeetMatch& match){
    if (!ValidMatchDate(match)) return false;;
    if (!ValidMatchScore(match)) return false;
    if (!SmthEmpty(match)) return false;
    
    return true;
}


void Sport::AddGames(int k, MeetMatch& n){
    for (int i = 0; i < k; i++) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the type of sport: ";
        cin >> n.NameOfSport;
        transform(n.NameOfSport.begin(), n.NameOfSport.end(),
                  n.NameOfSport.begin(), ::toupper);
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the name of the first command: ";
        cin >> n.TeamName1;
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the name of the second command: ";
        cin >> n.TeamName2;
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the number of points of the first team: ";
        cin >> n.scoreFT;
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the number of points of the first team: ";
        cin >> n.scoreST;
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--" << PRETTY::DEFAULT << "Enter the date of match: ";
        n.date = PrettyDateInput();
        if (FullValidCheck(n) == true){
            all_games.push_back(n);
            cout << endl << PRETTY::RED << PRETTY::BLINKING_TEXT << "==" << PRETTY::DEFAULT
                 << "Match is successfully added" << PRETTY::RED << PRETTY::BLINKING_TEXT << "!" << PRETTY::DEFAULT << endl;
        } else {
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "! "
                 << PRETTY::DEFAULT <<  "Match is not added because of wrong information..." << endl;
        }
    }
}

void Sport::RemoveGame(int d, string& s) {
    int cnt = 0;
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    auto it = all_games.begin();
    auto it_end = all_games.end();
    
    while (it != it_end) {
        if ((it->date == d) && (it->NameOfSport == s)) {

            cout << endl << endl << PRETTY::RED << PRETTY::BLINKING_TEXT << "==="
                 << PRETTY::DEFAULT <<"Match found:" << endl;
            cout << "Date: " << setfill('0') << setw(2)
                 << it->date / 1000000 << "." << setfill('0') << setw(2) << (it->date / 10000) % 100
                 << "." << it->date % 10000 << endl;
            cout << "Sport: " << it->NameOfSport << endl;
            cout << "Teams: " << it->TeamName1
                 << " vs " << it->TeamName2 << endl;
            cout << "Score: " << it->scoreFT
                 << ":" << it->scoreST << endl;

            char c;
            cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "=="
                 << PRETTY::DEFAULT << "Delete this match (y/n)?: ";
            cin >> c;
            if ((c == 'y') || (c == 'Y')) {
                bool need_escape = (next(it) == it_end);
                it = all_games.erase(it);
                cnt++;
                cout << endl << PRETTY::RED << PRETTY::BLINKING_TEXT << "==" << PRETTY::DEFAULT
                     << "Match was successfully deleted" << PRETTY::RED << PRETTY::BLINKING_TEXT << "!" << PRETTY::DEFAULT << endl;
                if (need_escape) break;
            }
            else if ((c == 'n') || (c == 'N')) {
                cout << endl << PRETTY::RED << PRETTY::BLINKING_TEXT << "==" << PRETTY::DEFAULT
                     << "Match was kept" << PRETTY::RED << PRETTY::BLINKING_TEXT << "!" << PRETTY::DEFAULT << endl;
                it++;
            }
            else {
                cout << PRETTY::RED << endl << PRETTY::BLINKING_TEXT << "!  " << PRETTY::DEFAULT
                     <<  "Unsupported command, match was kept" << endl;
                it++;
            }
        } else it++ ; //большой if закрылся
    }
    if (cnt > 0) {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << endl << "==="
             << PRETTY::DEFAULT << "Removed " << PRETTY::RED << cnt << PRETTY::DEFAULT <<" matches"
             << PRETTY::RED << PRETTY::BLINKING_TEXT << "!" << PRETTY::DEFAULT << endl;
    } else {
        cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "===" << PRETTY::DEFAULT
             << "No matches were deleted" << endl << PRETTY::DEFAULT;
    }
}

void Sport::EditGame(string& sport_name, int d) {
    int cnt = 0;

    transform(sport_name.begin(), sport_name.end(), sport_name.begin(), ::toupper);

    auto it = all_games.begin();
    auto it_end = all_games.end();

    while (it != it_end) {
        if ((it->date == d) && (it->NameOfSport == sport_name)) {
            cout << endl << endl << PRETTY::RED << PRETTY::BLINKING_TEXT << "==="
                 << PRETTY::DEFAULT <<"Match found:" << endl;
            cout << "Date: " << setfill('0') << setw(2)
                 << it->date / 1000000 << "." << setfill('0') << setw(2) << (it->date / 10000) % 100
                 << "." << it->date % 10000 << endl;
            cout << "Sport: " << it->NameOfSport << endl;
            cout << "Teams: " << it->TeamName1
                 << " vs " << it->TeamName2 << endl;
            cout << "Score: " << it->scoreFT
                 << ":" << it->scoreST << endl;

            char c;
            cout << "Do you want to edit this match (y/n)?: ";
            cin >> c;

            if ((c == 'y') || (c == 'Y')) {
                MeetMatch tmp;
                string smth;

                cout << "New sport name: ";
                cin >> smth;
                tmp.NameOfSport = smth;
                transform(tmp.NameOfSport.begin(), tmp.NameOfSport.end(),
                          tmp.NameOfSport.begin(), ::toupper);

                cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                     << PRETTY::DEFAULT << "New first team: ";
                cin >> smth;
                tmp.TeamName1 = smth;

                cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                     << PRETTY::DEFAULT << "New second team: ";
                cin >> smth;
                tmp.TeamName2 = smth;

                cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                     << PRETTY::DEFAULT << "New first team score: ";
                cin >> smth;
                tmp.scoreFT = stoi(smth);

                cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                     << PRETTY::DEFAULT << "New second team score: ";
                cin >> smth;
                tmp.scoreST = stoi(smth);

                cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "--"
                     << PRETTY::DEFAULT << "New date: ";
                int k = PrettyDateInput();
                tmp.date = k;
                cnt++;
                if (FullValidCheck(tmp)){
                    *it = tmp;
                    cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "==="
                         << PRETTY::DEFAULT << "Match was successfully edited" << PRETTY::RED << PRETTY::BLINKING_TEXT << "!" << PRETTY::DEFAULT << endl;
                    cout << tmp << endl;
                } else {
                    cout << PRETTY::RED << "!" << PRETTY::DEFAULT
                         <<  "Match wasn't edit because of wrong information" << endl;
                }
            }
        }
        it++;
    }
    if (cnt == 0) cout << PRETTY::RED << PRETTY::BLINKING_TEXT << "==="
                       << PRETTY::DEFAULT << "No matches were edited" << endl;
}



// Пункт 1 задания
vector<Schedule> Sport::SearchGames(string& sport_name){
    vector<Schedule> schedule_of_games;
    transform(sport_name.begin(), sport_name.end(), sport_name.begin(), ::toupper);

    for (auto& game : all_games) {
        if (game.NameOfSport == sport_name) {
            Schedule s;
            s.TeamName1 = game.TeamName1;
            s.TeamName2 = game.TeamName2;
            s.date = game.date;
            schedule_of_games.push_back(s);
        }
    }
    return schedule_of_games;
}



int Sport::CalcucationOfPoints(string& sn,const string& team_name) {
    int total = 0;
    
    transform(sn.begin(), sn.end(), sn.begin(), ::toupper);
    
    for (unsigned int i = 0; i < all_games.size(); i++){
        if (all_games[i].NameOfSport == sn){
            if (all_games[i].TeamName1 == team_name) total += all_games[i].scoreFT;
            if (all_games[i].TeamName2 == team_name) total += all_games[i].scoreST;
        }
    }
    return total;
}


//Пункт 2 задания
vector<LeaderPoints> Sport::ThreeLeaders(string& sport_name){
    vector<LeaderPoints> leaders;

    transform(sport_name.begin(), sport_name.end(), sport_name.begin(), ::toupper);
    for (auto& game : all_games){
        if (game.NameOfSport == sport_name) {
            if (find_if(leaders.begin(),
                        leaders.end(),
                        [&](LeaderPoints leader)
            {return (leader.TeamName == game.TeamName1);})
                    == leaders.end())//лямбда функция
            {
                leaders.push_back(LeaderPoints(game.TeamName1));
            }
            if (find_if(leaders.begin(),
                        leaders.end(),
                        [&](LeaderPoints leader){return (leader.TeamName == game.TeamName2);})
                    == leaders.end()) {
                leaders.push_back(game.TeamName2);
            }
        }
    }
    for (auto& i : leaders){
        i.Score = CalcucationOfPoints(sport_name, i.TeamName);
    }


    //сортировка пузырьком
    for (unsigned int i = 0; i < leaders.size(); i++){
        for (unsigned int j = 0; j < leaders.size()-1; j++){
            if (leaders[j].Score < leaders[j+1].Score) {
                swap(leaders[j], leaders[j+1]);
            }
        }
    }
    leaders.resize(3);
    return leaders;
}


//Пункт 3 задания
vector<LeaderPoints> Sport::LastLeaders(string& sport_name){
    vector<LeaderPoints> last_leaders;
    
    transform(sport_name.begin(), sport_name.end(), sport_name.begin(), ::toupper);
    
    //поиск прошлого года
    int last_year = (all_games[0].date % 1000);
    for (unsigned int i = 0; i<all_games.size(); i++) {
        last_year = max(last_year, (all_games[i].date % 1000));
    }
    last_year = last_year - 1;
    
    
    for (auto& game : all_games){
        if ((game.NameOfSport == sport_name) && ((game.date % 1000) == last_year)) {
            if (find_if(last_leaders.begin(),
                        last_leaders.end(),
                        [&](LeaderPoints last_leaders)
            {return (last_leaders.TeamName == game.TeamName1);}) == last_leaders.end()) {
                last_leaders.push_back(game.TeamName1);
            }
            
            if (find_if(last_leaders.begin(),
                        last_leaders.end(),
                        [&](LeaderPoints last_leaders)
            {return (last_leaders.TeamName == game.TeamName2);}) == last_leaders.end()) {
                last_leaders.push_back(game.TeamName2); {
                    
                }
            }
        }
    }
    for (auto& i : last_leaders){
        i.Score = CalcucationOfPoints(sport_name, i.TeamName);
    }
    for (unsigned int i = 0; i < last_leaders.size(); i++){
        for (unsigned int j = 0; j < last_leaders.size()-1; j++){
            if (last_leaders[j].Score < last_leaders[j+1].Score) {
                swap(last_leaders[j], last_leaders[j+1]);
            }
        }
    }
    
    last_leaders.resize(1);
    return last_leaders;
}
