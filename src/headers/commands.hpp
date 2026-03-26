#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <zlib.h>
#include <bits/stdc++.h>
#include <helpers.hpp>
using namespace std;
using namespace filesystem;

int handleCommands(int argc, char *argv[]);
int handleInit(int argc, char *argv[]);
int handleCatFile(int argc, char *argv[]);