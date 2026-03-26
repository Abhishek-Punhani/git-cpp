#include <headers/commands.hpp>
int handleWriteTree(int argc, char *argv[])
{
    path p;
    vector<string> blobs;
    if (argc > 1)
        p = argv[1];
    else
        p = path(__FILE__).parent_path();

    error_code ec;
    if (!exists(p, ec))
    {
       return error("Path does not exist: " + p.string());
    }
    string tree_blob = map_directory(p, ec);
    cout << tree_blob << endl;
    return 0;
}