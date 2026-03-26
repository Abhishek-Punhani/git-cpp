#include <headers/commands.hpp>

int handleInit(int argc, char *argv[])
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
            return error("Failed to create .git/HEAD file.");
        }
        cout << "Initialized git directory\n";
        return EXIT_SUCCESS;
    }
    catch (const filesystem_error &e)
    {
        return error(string(e.what()));
    }

    return EXIT_SUCCESS;
}
