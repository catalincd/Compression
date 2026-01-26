#include "utils.hpp"

namespace utils
{


bool bitReader::readBit(bool &b)
{
    if (count == 0) {
        int c = in.get();
        if (c == EOF) return false;
        buffer = (unsigned char)c;
        count = 8;
    }
    b = (buffer >> (count - 1)) & 1;
    count--;
    return true;
}

bool bitReader::readByte(unsigned char &b)
{
    b = 0;
    for (int i = 0; i < 8; ++i) {
        bool bit;
        if (!readBit(bit)) return false;
        b = (b << 1) | bit;
    }
    return true;
}

void bitWriter::writeBit(bool b)
{
    buffer = (buffer << 1) | b;
    count++;
    if (count == 8) flush();
}

void bitWriter::writeByte(unsigned char b)
{
    for (int i = 7; i >= 0; --i) writeBit((b >> i) & 1);
}

void bitWriter::flush()
{
    if (count == 0) return;
    buffer <<= (8 - count);
    out.put(buffer);
    buffer = 0;
    count = 0;
}


bool compareFiles(const std::string &file1, const std::string &file2) 
{
    std::ifstream f1(file1, std::ios::binary);
    std::ifstream f2(file2, std::ios::binary);
    if (!f1 || !f2) return false;

    char c1, c2;
    while (f1.get(c1) && f2.get(c2)) {
        if (c1 != c2) return false;
    }
    return f1.eof() && f2.eof();
}

float getCompressionRatio(const std::string &src, const std::string &comp)
{
    try 
    {
        auto srcSize = std::filesystem::file_size(src);
        auto compSize = std::filesystem::file_size(comp);

        if (srcSize == 0) {
            std::cerr << "Source file size is zero\n";
            return 1;
        }

        float ratio = static_cast<float>(compSize) / srcSize;
        return ratio;
    }
    catch (const std::filesystem::filesystem_error& e) {
        std::cerr << e.what() << '\n';
    }
    return 1;
}

}
