#include <headers/helpers.hpp>
#include <filesystem>
#include <fstream>

string readFileContents(const string &pathStr)
{
    std::ifstream ifs(pathStr, ios::binary);
    if (!ifs)
        throw runtime_error("Failed to open file: " + pathStr);
    string content((istreambuf_iterator<char>(ifs)), istreambuf_iterator<char>());
    return content;
}

void writeFileContents(const string &pathStr, const string &data)
{
    std::ofstream ofs(pathStr, ios::binary);
    if (!ofs)
        throw runtime_error("Failed to open file for writing: " + pathStr);
    ofs.write(data.data(), static_cast<std::streamsize>(data.size()));
}
