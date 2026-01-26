#include "utils.hpp"
#include "huffman.hpp"

using namespace std;

class BitWriter {
    ofstream &out;
    unsigned char buffer;
    int count;
public:
    BitWriter(ofstream &ofs) : out(ofs), buffer(0), count(0) {}
    void writeBit(bool b) {
        buffer = (buffer << 1) | b;
        count++;
        if (count == 8) flush();
    }
    void writeByte(unsigned char b) {
        for (int i = 7; i >= 0; --i) writeBit((b >> i) & 1);
    }
    void flush() {
        if (count == 0) return;
        buffer <<= (8 - count);
        out.put(buffer);
        buffer = 0;
        count = 0;
    }
};

class BitReader {
    ifstream &in;
    unsigned char buffer;
    int count;
public:
    BitReader(ifstream &ifs) : in(ifs), buffer(0), count(0) {}
    bool readBit(bool &b) {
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
    bool readByte(unsigned char &b) {
        b = 0;
        for (int i = 0; i < 8; ++i) {
            bool bit;
            if (!readBit(bit)) return false;
            b = (b << 1) | bit;
        }
        return true;
    }
};


int main() 
{
    string inputFile = "calc.exe";
    string compressedFile = "compressed.bin";
    string reconstructedFile = "reconstructed.exe";

    huffman::dynamic encoder;
    encoder.encodeFile(inputFile, compressedFile);
    cout << "File compressed to: " << compressedFile << endl;
    cout << "Compression ratio: " << utils::getCompressionRatio(inputFile, compressedFile) << std::endl;

    huffman::dynamic decoder;
    decoder.decodeFile(compressedFile, reconstructedFile);
    cout << "File decompressed to: " << reconstructedFile << endl;

    // if (utils::compareFiles(inputFile, reconstructedFile))
    //     cout << "Matching\n";
    // else
    //     cout << "Differ.\n";

    return 0;
}
