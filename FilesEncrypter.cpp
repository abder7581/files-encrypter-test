#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <unordered_map>
#define PASS_LEN 8
std::string encrypt(std::string input,std::string password) {
    std::string out;
    if (password.length() != PASS_LEN) {
        std::cerr << "password should be 8 chars";
        return out;
    }
    for (int i = 0; i < input.length(); i++) {
        out += input[i] ^ password[i % password.length()];
    }
    std::hash<std::string> hasher;
    unsigned int password_hash = hasher(password);
    char bytes[] = { 
        password_hash ,
        password_hash >> 1 * 8,
        password_hash >> 2 * 8, 
        password_hash >> 3*8 };
    for (char byte : bytes) {
        out.push_back(byte);
    }
    std::cout << std::endl;
    return out;
}
std::string decrypt(std::string input, std::string password) {
    std::string out;
    std::hash<std::string> hasher;
    unsigned int password_hash = hasher(password);
    char bytes[] = {
        password_hash ,
        password_hash >> 1 * 8,
        password_hash >> 2 * 8,
        password_hash >> 3 * 8 };
    for (int i = 1; i <= 4; i++) {
        if (bytes[sizeof(bytes)-i] != input[input.length()-i]) {
            std::cout << "password is wrong\n";
            return out;
        }
    }
    for (int i = 0; i < input.length() - 4; i++) {
        out += input[i] ^ password[i % password.length()];
    }
    return out;
}
int main()
{
    std::cout << "encrypt (e) or decrypt (d): ";
    std::string option_s;
    std::getline(std::cin, option_s);
    char option = option_s[0];
    std::string file_path;
    std::cout << "write the file path: ";
    std::getline(std::cin, file_path);
    std::cout << "password (size: 8 )?: ";
    std::string password;
    std::getline(std::cin, password);
    std::ifstream r(file_path);
    if (r.fail()) {
        std::cout << "file doesn't exist";
        return 1;
    }
    std::string file_content;
    std::string line;
    while (std::getline(r, line)) {
        if (option == 'e')    line += '\n';
        file_content += line ;
    }
#define WR w << file_content;\
           w.close();
    if ('e' == option){
        file_content = encrypt(file_content,password);
        std::ofstream w(file_path + ".ecptd");
        WR
    }else if ('d' == option) {
        file_content = decrypt(file_content, password);
        std::string extension = ".ecptd";
        std::ofstream w(file_path.erase(file_path.find(extension),extension.length()));
        WR
    }else {
        std::cout << "this option is unaviable!";
        return 1;
    }
    r.close();
    return 0;
}
