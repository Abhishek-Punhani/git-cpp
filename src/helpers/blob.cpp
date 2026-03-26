#include <headers/commands.hpp>
string to_tree_blob(string &name, int mode, string content)
{
    string blob_string = to_string(mode) + " " + name + '\0' + sha1_byte(content) + '\n';
    string blobObj = "blob " + to_string(content.size()) + '\0' + content;
    string sha = sha1(blobObj);
    string dir = sha.substr(0, 2);
    string file = sha.substr(2);
    string objPath = ".git/objects/" + dir + "/" + file;
    writeFileContents(objPath, compressZlib(blobObj));
    return to_string(mode) + " " + name + '\0' + sha1_byte(blobObj);
}