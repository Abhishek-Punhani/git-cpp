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
    else
    {
        cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
