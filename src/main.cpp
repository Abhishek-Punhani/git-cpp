#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <zlib.h>
using namespace std;
using namespace filesystem;

static string decompressZlib(const string &compressed)
{
    z_stream zs{};
    if (inflateInit(&zs) != Z_OK)
    {
        throw runtime_error("inflateInit failed");
    }

    zs.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(compressed.data()));
    zs.avail_in = static_cast<uInt>(compressed.size());

    string out;
    vector<char> buffer(32768);

    int ret;
    do
    {
        zs.next_out = reinterpret_cast<Bytef *>(buffer.data());
        zs.avail_out = static_cast<uInt>(buffer.size());

        ret = inflate(&zs, 0);
        if (ret != Z_OK && ret != Z_STREAM_END)
        {
            inflateEnd(&zs);
            throw runtime_error("inflate failed");
        }

        out.append(buffer.data(), buffer.size() - zs.avail_out);
    } while (ret != Z_STREAM_END);

    inflateEnd(&zs);
    return out;
}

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
    else if (command == "cat-file")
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
    }
    else
    {
        cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
