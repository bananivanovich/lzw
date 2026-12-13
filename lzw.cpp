#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

const int MAX_SIZE = 65535;

std::string readF(const char* name) {
    std::ifstream in(name, std::ios::binary);
    std::string data;
    char c;
    while (in.get(c)) data += c;
    return data;
}

void writeF(const char* name, const std::string& data) {
    std::ofstream out(name, std::ios::binary);
    out.write(data.data(), data.size());
}

std::string szhat(const std::string& data) {
    std::map<std::string, int> dict;
    for (int i = 0; i < 256; i++)
    {
        dict[std::string(1, (char)i)] = i;
    }
    std::string result;
    std::string w = "";
    for (char c : data) {
        if (dict.count(w + c)) {
            w = w + c;
        } else {
            int code = dict[w];
            result += (char)(code >> 8);
            result += (char)(code & 255);
            if ((int)dict.size() < MAX_SIZE)
                dict[w + c] = dict.size();
            w = std::string(1, c);
        }
    }
    if (w != "") {
        int code = dict[w];
        result += (char)(code >> 8);
        result += (char)(code & 255);
    }
    return result;
}
bool obr(const std::string& data, std::string& result) {
    std::vector<std::string> dict;
    for (int i = 0; i < 256; i++)
        dict.push_back(std::string(1, (char)i));

    result = "";
    std::string w = "";
    for (size_t i = 0; i + 1 < data.size(); i += 2)
    {
        int code = ((unsigned char)data[i] << 8) | (unsigned char)data[i + 1];

        std::string entry;
        if (code < (int)dict.size())
            entry = dict[code];
        else if (code == (int)dict.size() && w != "")
            entry = w + w[0];
        else
            return false;
        result += entry;
        if (w != "" && (int)dict.size() < MAX_SIZE)
            dict.push_back(w + entry[0]);
        w = entry;
    }
    return data.size() % 2 == 0;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cout << "файл: " << argv[0] << " режим\n";
        return 1;
    }
    std::string mode = argv[1];
    std::string input = readF(argv[2]);
    std::string output;

    if (mode == "c") {
        output = szhat(input);
    } else if (mode == "d") {
        if (!obr(input, output)) {
            std::cout << "не LZW\n";
            return 1;
        }
    } else {
        std::cout << "Режим ошиька\n";
        return 1;
    }
    writeF(argv[3], output);
    std::cout << input.size() << " - " << output.size() << " байт\n";
    return 0;
}
