#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <exception>
#include <filesystem>

#include <openssl/sha.h>
#include <zlib.h>

using namespace std;
using namespace std::filesystem;

int handleHashObject(int argc, char *argv[]);
int handleCatFile(int argc, char *argv[]);
int handleCommands(int argc, char *argv[]);
int handleInit(int argc, char *argv[]);

string sha1(const string &input);
string decompressZlib(const string &compressed);
string compressZlib(const string &input);

#endif
