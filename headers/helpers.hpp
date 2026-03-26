#ifndef COMMANDS_HPP
#define COMMANDS_HPP
#include <bits/stdc++.h>
using namespace std;
string decompressZlib(const string &compressed);
string sha1(const string &input);
string compressZlib(const string &input);
int error(const string &msg);
// File helpers
string readFileContents(const string &path);
void writeFileContents(const string &path, const string &data);
#endif