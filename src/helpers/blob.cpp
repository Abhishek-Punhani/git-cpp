#include <headers/commands.hpp>
string to_tree_blob(string &name, int mode,string content)
{
    string blob_string = to_string(mode) + " " + name + '\0'+ sha1(content)+'\n';
    string zlib_compressed = compressZlib(content);
    return zlib_compressed;
}