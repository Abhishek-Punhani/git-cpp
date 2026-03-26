#include <headers/commands.hpp>

int handleCatFile(int argc, char *argv[])
{
    if (argc < 4)
    {
        cerr << "Usage: cat-file -p <object_sha>\n";
        return EXIT_FAILURE;
    }

    string mode = argv[2];
    if (mode != "-p")
    {
        cerr << mode << '\n';
        return EXIT_FAILURE;
    }
    string arg = static_cast<string>(argv[3]);
    if (arg.size() < 3)
    {
        cerr << "Invalid object hash.\n";
        return EXIT_FAILURE;
    }
    string dir = arg.substr(0, 2);
    string file_name = arg.substr(2);
    path objectPath = ".git/objects/" + dir + "/" + file_name;
    if (!exists(objectPath))
    {
        cerr << "Object not found.\n";
        return EXIT_FAILURE;
    }
    ifstream objectFile(objectPath, ios::binary);
    if (!objectFile.is_open())
    {
        cerr << "Failed to open object file.\n";
        return EXIT_FAILURE;
    }
    string content((istreambuf_iterator<char>(objectFile)), istreambuf_iterator<char>());
    objectFile.close();

    string decompressed;
    try
    {
        decompressed = decompressZlib(content);
    }
    catch (const exception &e)
    {
        cerr << "Failed to decompress object file.\n";
        return EXIT_FAILURE;
    }

    size_t nullPos = decompressed.find('\0');
    if (nullPos != string::npos)
    {
        cout << decompressed.substr(nullPos + 1);
    }
    else
    {
        cout << decompressed;
    }
    return EXIT_SUCCESS;
}
