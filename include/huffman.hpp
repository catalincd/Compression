#include "utils.hpp"

namespace huffman 
{

struct Node 
{
    char symbol;
    int weight;
    Node *left, *right, *parent;
    int order;
    bool isNYT;

    Node(char s = '\0', int w = 0, bool nyt = false)
        : symbol(s), weight(w), left(nullptr), right(nullptr), parent(nullptr), order(0), isNYT(nyt) {}
};

class dynamic {
    Node *root;
    Node *NYT;
    std::unordered_map<char, Node*> symbolNode;
    int maxOrder;

    void swapNodes(Node *a, Node *b);
    void updateTree(Node *node);
    void findHighest(Node *current, int weight, Node *&highest, Node *avoid);
    void getCode(Node *node, std::vector<bool> &code);

public:
    dynamic();
    void encodeSymbol(char symbol, std::vector<bool> &outBits);
    void encodeFile(const std::string &inputFile, const std::string &outputFile);
    char decodeNext(utils::bitReader &br);
    void decodeFile(const std::string &inputFile, const std::string &outputFile);
};


}