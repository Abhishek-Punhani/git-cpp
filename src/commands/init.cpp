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
            cerr << "Failed to create .git/HEAD file.\n";
            return EXIT_FAILURE;
        }
        cout << "Initialized git directory\n";
        return EXIT_SUCCESS;
    }
    catch (const filesystem_error &e)
    {
        cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
