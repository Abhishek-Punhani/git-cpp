#include <headers/commands.hpp>
int handleHashObject(int argc, char *argv[])
{
    if (argc < 4)
    {
        cerr << "Usage: hash-object -w <string>\n";
        return EXIT_FAILURE;
    }

    string mode = argv[2];
    if (mode != "-w")
    {
        cerr << mode << '\n';
        return EXIT_FAILURE;
    }
    string arg = static_cast<string>(argv[3]);
    if (arg.size() < 3)
    {
        cerr << "Invalid object string.\n";
        return EXIT_FAILURE;
    }
    string sha = sha1(arg);
    {
        ifstream ifs(arg, ios::binary);
        if (ifs)
        {
            // Read entire file into arg
            ifs.seekg(0, ios::end);
            std::streamoff size = ifs.tellg();
            ifs.seekg(0, ios::beg);
            string file_data;
            if (size > 0)
            {
                file_data.resize(static_cast<size_t>(size));
                ifs.read(&file_data[0], size);
            }
            else
            {
                file_data.assign(istreambuf_iterator<char>(ifs), istreambuf_iterator<char>());
            }
            ifs.close();
            arg = std::move(file_data);
            sha = sha1(arg);
        }
    }
    string dir = sha.substr(0, 2);
    string file_name = sha.substr(2);
    string header = "blob " + to_string(arg.size()) + '\0';
    string content = header + arg;
    string zlib_compressed = compressZlib(content);
    try
    {
        create_directories(".git/objects/" + dir);
    }
    catch (const exception &e)
    {
        cerr << "Failed to create object directory: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    string path = ".git/objects/" + dir + "/" + file_name;
    ofstream ofs(path, ios::binary);
    if (!ofs)
    {
        cerr << "Failed to write object file.\n";
        return EXIT_FAILURE;
    }
    ofs.write(zlib_compressed.data(), static_cast<std::streamsize>(zlib_compressed.size()));
    ofs.close();
    cout<<sha<<endl;
    return EXIT_SUCCESS;
}