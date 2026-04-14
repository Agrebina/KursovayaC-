#include <direct.h>
#include "fileio.h"
#include "sport.h"

using namespace  std;

string get_working_path()
{
   char temp[PATH_MAX];
   return (getcwd(temp, sizeof(temp)) ? string( temp ) : string("") );
}

void Fileio_text::save_to_file(const string& file_name,  Sport& m){
    m.save_to_file(file_name);
};
void Fileio_text::load_from_file(const string& file_name, Sport& m){
    m.create_data_base_ByFile(file_name);
}


void Fileio_crypt::save_to_file(const string& f_name, Sport& m){
    string path = get_working_path();
    string tmp_file = std::tmpnam(nullptr);
    tmp_file = path + "\\" + tmp_file;
    m.save_to_file(tmp_file);
    string command = path_openssl + " enc -aes-256-cbc -in " + tmp_file +" -out " \
            + f_name +" -iter 29 -pass pass:" + password;
    cout << endl << command << endl;
    system(command.c_str());
    if (remove(tmp_file.c_str()) != 0)
    {
        cout << "! Can't remove file!" << endl;
    }
}
void Fileio_crypt::load_from_file(const string& f_name, Sport& m){
    string path = get_working_path();
    string tmp_file = std::tmpnam(nullptr);
    tmp_file = path + "\\" + tmp_file;
    string command = path_openssl + " enc -aes-256-cbc -d -in " + f_name + " -out " + \
            tmp_file + " -iter 29 -pass pass:" + password;
    cout << endl << command << endl;
    system(command.c_str());
    m.create_data_base_ByFile(tmp_file);
    if (remove(tmp_file.c_str()) != 0) {
        cout << "! Can't remove file!" << endl;
    }
}
