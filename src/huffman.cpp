#include "huffman.hpp"

namespace huffman 
{

void dynamic::swapNodes(Node *a, Node *b) 
{
    if (!a || !b || a == b || a->parent == b || b->parent == a) return;
    Node *ap = a->parent;
    Node *bp = b->parent;

    if (ap->left == a) ap->left = b;
    else ap->right = b;
    if (bp->left == b) bp->left = a;
    else bp->right = a;

    std::swap(a->parent, b->parent);
    std::swap(a->order, b->order);
}

void dynamic::updateTree(Node *node) 
{
    while (node) {
        Node *highest = node;
        findHighest(root, node->weight, highest, node);
        if (highest != node) swapNodes(node, highest);
        node->weight++;
        node = node->parent;
    }
}

void dynamic::findHighest(Node *current, int weight, Node *&highest, Node *avoid) 
{
    if (!current) return;
    if (current->weight == weight && current->order > highest->order && current != avoid)
        highest = current;
    findHighest(current->left, weight, highest, avoid);
    findHighest(current->right, weight, highest, avoid);
}

void dynamic::getCode(Node *node, std::vector<bool> &code) 
{
    if (!node->parent) return;
    if (node->parent->left == node) code.insert(code.begin(), false);
    else code.insert(code.begin(), true);
    getCode(node->parent, code);
}


dynamic::dynamic() 
{
    root = new Node('\0', 0, true);
    NYT = root;
    maxOrder = 512;
    root->order = maxOrder;
}

void dynamic::encodeSymbol(char symbol, std::vector<bool> &outBits)
{
    std::vector<bool> code;
    if (symbolNode.find(symbol) != symbolNode.end()) {
        getCode(symbolNode[symbol], code);
    } else {
        getCode(NYT, code);
        for (int i = 7; i >= 0; --i) code.push_back((symbol >> i) & 1);

        Node *newInternal = new Node('\0', 0);
        Node *newSymbol = new Node(symbol, 1);

        newInternal->left = NYT;
        newInternal->right = newSymbol;
        newInternal->order = NYT->order - 1;
        newInternal->parent = NYT->parent;

        if (NYT->parent) {
            if (NYT->parent->left == NYT) NYT->parent->left = newInternal;
            else NYT->parent->right = newInternal;
        } else {
            root = newInternal;
        }

        NYT->parent = newInternal;
        newSymbol->parent = newInternal;
        newSymbol->order = newInternal->order - 1;

        symbolNode[symbol] = newSymbol;
        NYT->order = newInternal->order - 2;

        updateTree(newInternal);
        outBits.insert(outBits.end(), code.begin(), code.end());
        return;
    }

    updateTree(symbolNode[symbol]);
    outBits.insert(outBits.end(), code.begin(), code.end());
}

void dynamic::encodeFile(const std::string &inputFile, const std::string &outputFile)
{
    std::ifstream fin(inputFile, std::ios::binary);
    std::ofstream fout(outputFile, std::ios::binary);
    if (!fin || !fout) { std::cerr << "File error!\n"; return; }

    utils::bitWriter bw(fout);
    char c;
    while (fin.get(c)) {
        std::vector<bool> bits;
        encodeSymbol(c, bits);
        for (bool b : bits) bw.writeBit(b);
    }
    bw.flush();
    fin.close();
    fout.close();
}

char dynamic::decodeNext(utils::bitReader &br) 
{
    Node *current = root;
    while (!current->isNYT && current->left && current->right) {
        bool b;
        if (!br.readBit(b)) return '\0';
        current = b ? current->right : current->left;
    }

    char symbol;
    if (current->isNYT) {
        unsigned char byte;
        if (!br.readByte(byte)) return '\0';
        symbol = byte;

        Node *newInternal = new Node('\0', 0);
        Node *newSymbol = new Node(symbol, 1);

        newInternal->left = NYT;
        newInternal->right = newSymbol;
        newInternal->order = NYT->order - 1;
        newInternal->parent = NYT->parent;

        if (NYT->parent) {
            if (NYT->parent->left == NYT) NYT->parent->left = newInternal;
            else NYT->parent->right = newInternal;
        } else root = newInternal;

        NYT->parent = newInternal;
        newSymbol->parent = newInternal;
        newSymbol->order = newInternal->order - 1;

        symbolNode[symbol] = newSymbol;
        NYT->order = newInternal->order - 2;

        updateTree(newInternal);
    } else {
        symbol = current->symbol;
        updateTree(current);
    }

    return symbol;
}

void dynamic::decodeFile(const std::string &inputFile, const std::string &outputFile)
{
    std::ifstream fin(inputFile, std::ios::binary);
    std::ofstream fout(outputFile, std::ios::binary);
    if (!fin || !fout) { std::cerr << "File error!\n"; return; }

    utils::bitReader br(fin);
    while (true)
    {
        char symbol = decodeNext(br);
        if (fin.eof() && symbol == '\0') break;
        fout.put(symbol);
    }

    fin.close();
    fout.close();
}

}