#include <headers/commands.hpp>

int handleCommands(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "No command provided\n";
        return EXIT_FAILURE;
    }

    string command = argv[1];
    if (command == "init")
        return handleInit(argc, argv);
    else if (command == "cat-file")
        return handleCatFile(argc, argv);
    else if (command == "hash-object")
        return handleHashObject(argc, argv);
    else if (command == "ls-tree")
        return handleLsTree(argc, argv);
    else
    {
        cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
