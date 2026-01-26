#pragma once

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <filesystem>

namespace utils
{

bool compareFiles(const std::string &file1, const std::string &file2);
float getCompressionRatio(const std::string &src, const std::string &comp);

class bitReader {
    std::ifstream &in;
    unsigned char buffer;
    int count;
public:
    bitReader(std::ifstream &ifs) : in(ifs), buffer(0), count(0) {}

    bool readBit(bool &b);
    bool readByte(unsigned char &b);
};

class bitWriter {
    std::ofstream &out;
    unsigned char buffer;
    int count;
public:
    bitWriter(std::ofstream &ofs) : out(ofs), buffer(0), count(0) {}
    void writeBit(bool b);
    void writeByte(unsigned char b);
    void flush();
};

}