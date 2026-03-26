#include<headers/commands.hpp>

int main(int argc, char *argv[])
{
    cout << unitbuf;
    cerr << unitbuf;
    if (argc < 2)
    {
        cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }

    return handleCommands(argc,argv);
}
