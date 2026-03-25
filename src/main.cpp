#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
using namespace std;
using namespace filesystem;
int main(int argc, char *argv[])
{
    cout << unitbuf;
    cerr << unitbuf;
    cerr << "Logs from your program will appear here!\n";
    if (argc < 2)
    {
        cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }

    string command = argv[1];

    if (command == "init")
    {
        try
        {
            create_directory(".git");
            create_directory(".git/objects");
            create_directory(".git/refs");
            ofstream headFile(".git/HEAD");
            if (headFile.is_open())
            {
                headFile << "ref: refs/heads/main\n";
                headFile.close();
            }
            else
            {
                cerr << "Failed to create .git/HEAD file.\n";
                return EXIT_FAILURE;
            }
            cout << "Initialized git directory\n";
        }
        catch (const filesystem_error &e)
        {
            cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }
    }
    if (command == "cat-file")
    {
        if (argv[2] != "-p")
        {
            cerr << "ERROR SPECIFY FILE USING -p" << '\n';
            return EXIT_FAILURE;
        }
        string arg = static_cast<string>(argv[3]);
        string dir=arg.substr(0,2);
        string file_name=arg.substr(3);
        path objectPath = ".git/objects/" + dir + "/" + file_name;
        if (!exists(objectPath)) {
            cerr << "Object not found.\n";
            return EXIT_FAILURE;
        }
        ifstream objectFile(objectPath, ios::binary);
        if (!objectFile.is_open()) {
            cerr << "Failed to open object file.\n";
            return EXIT_FAILURE;
        }
        string content((istreambuf_iterator<char>(objectFile)), istreambuf_iterator<char>());
        objectFile.close();
        size_t nullPos = content.find('\0');
        if (nullPos != string::npos) {
            cout << content.substr(nullPos + 1);
        } else {
            cout << content;
        }

    }
    else
    {
        cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
