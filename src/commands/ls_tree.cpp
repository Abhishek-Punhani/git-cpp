#include <headers/commands.hpp>
int handleLsTree(int argc, char *argv[])
{
    if (argc < 4)
    {
        cerr << "Usage: ls-tree --name-only <tree_sha>\n";
        return EXIT_FAILURE;
    }

    string mode = argv[2];
    if (mode != "--name-only")
    {
        cerr << mode << '\n';
        return EXIT_FAILURE;
    }
    string sha = static_cast<string>(argv[3]);
    string dir = sha.substr(0, 2);
    string file_name = sha.substr(2);
    string path = ".git/objects/" + dir + "/" + file_name;
    ifstream file(path, ios::binary);
    if (!file.is_open())
    {
        cerr << "Error: cannot open file " << path << endl;
        return EXIT_FAILURE;
    }
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    string decompressed = decompressZlib(content);
    size_t nullPos = decompressed.find('\0');
    size_t i = nullPos + 1;
    while (i < decompressed.size())
    {
        // Find space after mode
        size_t spacePos = decompressed.find(' ', i);
        if (spacePos == string::npos)
            break;
        string mode = decompressed.substr(i, spacePos - i);

        // Find null after name
        size_t nullPosEntry = decompressed.find('\0', spacePos);
        if (nullPosEntry == string::npos)
            break;
        string name = decompressed.substr(spacePos + 1, nullPosEntry - spacePos - 1);

        // Skip SHA (20 bytes)
        i = nullPosEntry + 1 + 20;

        // Print name
        cout << name << endl;
    }
    return EXIT_SUCCESS;
}