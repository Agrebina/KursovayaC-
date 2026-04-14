#ifndef FILEIO_H
#define FILEIO_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <ctime>

using namespace  std;
class Sport;
class Fileio
{
public:
    Fileio(){};
    virtual ~Fileio(){};
    virtual void save_to_file(const string&,  Sport&) = 0;
    virtual void load_from_file(const string&, Sport&) = 0;
};

class Fileio_text :public Fileio
{
public:
    Fileio_text(){};
    virtual void save_to_file(const string& file_name,  Sport& m);
    virtual void load_from_file(const string& file_name, Sport& m);
};

class Fileio_crypt :public Fileio
{
    string path_openssl = "c:\\work\\openSSL\\bin\\openssl.exe";
    string password = "SecretKey!";
public:
    Fileio_crypt(){};
    virtual void save_to_file(const string& f_name, Sport& m);
    virtual void load_from_file(const string& f_name, Sport& m);
};
#endif // FILEIO_H
