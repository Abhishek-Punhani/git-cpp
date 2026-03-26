#include<headers/commands.hpp>

string sha1(const string& input) {
    unsigned char hash[SHA_DIGEST_LENGTH]; // SHA_DIGEST_LENGTH is 20 bytes
    SHA1(reinterpret_cast<const unsigned char*>(input.c_str()), input.length(), hash);

    stringstream ss;
    ss << hex << setfill('0');
    for (unsigned char byte : hash) {
        ss << setw(2) << static_cast<unsigned int>(byte);
    }
    return ss.str();
}
