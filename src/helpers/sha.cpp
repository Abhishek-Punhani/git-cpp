#include <headers/commands.hpp>

string sha1_byte(const string &input)
{
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char *>(input.data()), input.size(), hash);
    ostringstream ss;
    ss << hex << setfill('0');
    for (size_t i = 0; i < SHA_DIGEST_LENGTH; ++i)
    {
        ss << setw(2) << static_cast<unsigned int>(hash[i]);
    }
    return ss.str();
}

string sha1(const string &input)
{
    auto hash = sha1_byte(input);
    ostringstream ss;
    ss << hex << setfill('0');
    for (unsigned char byte : hash)
    {
        ss << setw(2) << static_cast<unsigned int>(byte);
    }
    return ss.str();
}
