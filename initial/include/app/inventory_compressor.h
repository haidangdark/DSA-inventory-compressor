#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"
//! thêm này vô để chạy test
/*namespace std {
    inline ostream& operator<<(ostream& os, const pair<char, int>& p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }
}*/
template<int treeOrder>
class HuffmanTree {
public:
    struct HuffmanNode {
        char symbol;
        int freq;
        int timestamp; // Thêm trường timestamp để theo dõi thời gian thêm vào heap
        XArrayList<HuffmanNode*> children;

        HuffmanNode(char s, int f) : symbol(s), freq(f), timestamp(0){} 
        HuffmanNode(int f, const XArrayList<HuffmanNode*>& childs) 
            : symbol('\0'), freq(f), children(childs),timestamp(0) {} 
        HuffmanNode(char s, int f, int t) : symbol(s), freq(f), timestamp(t) {} 
        HuffmanNode(int f, const XArrayList<HuffmanNode*>& childs, int t) 
                : symbol('\0'), freq(f), timestamp(t), children(childs) {} 
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>>& symbolsFreqs);
    void generateCodes(xMap<char, std::string>& table);
    std::string decode(const std::string& huffmanCode);

private:
HuffmanNode* root;
void deleteNode(HuffmanNode* node) {
    if (node == nullptr) return;
    for (int i = 0; i < node->children.size(); i++) {
        deleteNode(node->children.get(i));
    }
    delete node;
}

static int compareNodes(HuffmanNode*& a, HuffmanNode*& b) {
    if (a->freq!=b->freq){
        return a->freq < b->freq ? -1:1;
    }
    return a->timestamp < b->timestamp ? -1 : 1;
}



char toHexDigit(int num) const {
    if (num < 0 || num >= treeOrder) return '0'; // Fallback
    if (treeOrder <= 10) {
        return '0' + num; // Mã từ '0' đến 'treeOrder-1'
    }
    // Hỗ trợ hệ 16: '0' đến '9', 'a' đến 'f'
    if (num <= 9) return '0' + num;
    return 'a' + (num - 10);
}

int fromHexDigit(char c) const {
    if (c >= '0' && c <= '9') {
        int num = c - '0';
        return num < treeOrder ? num : -1;
    }
    if (treeOrder > 10) {
        if (c >= 'a' && c <= 'f') {
            int num = 10 + (c - 'a');
            return num < treeOrder ? num : -1;
        }
        if (c >= 'A' && c <= 'F') {
            int num = 10 + (c - 'A');
            return num < treeOrder ? num : -1;
        }
    }
    return -1; // Invalid
}

void recursion_lambda (HuffmanNode* node, string address, xMap<char, std::string> &table){
    if (node==nullptr){
        return;
    }
    if (node->children.empty() && node->symbol != '\0') {
        table.put(node->symbol, address.empty() ? "0" : address);
        return;
    }

    for (int i = 0; i < node->children.size(); i++) { 
        HuffmanNode* child = node->children.get(i);
        recursion_lambda(child, address+toHexDigit(i),table);
    }
}
};

template<int treeOrder>
class InventoryCompressor {
public:
    InventoryCompressor(InventoryManager* manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string encodeHuffman(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string decodeHuffman(const std::string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, std::string& nameOutput);

private:
    xMap<char, std::string>* huffmanTable;
    InventoryManager* invManager;
    HuffmanTree<treeOrder>* tree;
};


#endif // INVENTORY_COMPRESSOR_H

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree()
{
    root = nullptr;
}

template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    //TODO
    deleteNode(root);
    root = nullptr;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>>& symbolsFreqs)
{
    //TODO
    if (symbolsFreqs.empty()) {
        return;
    }
    static int timestamp = 0;  // Biến toàn cục để theo dõi timestamp
    Heap<HuffmanNode*> heap(compareNodes);

    


    // Thêm các node vào heap
    for (auto& child : symbolsFreqs) {
        HuffmanNode* new_child = new HuffmanNode(child.first, child.second, timestamp);
        timestamp+=1;
        heap.push(new_child);
        if (symbolsFreqs.size()==1) {
            heap.push(new HuffmanNode('\0',0,timestamp));
            timestamp++;
        }
    }
    int length = heap.size();
    int dummy = (length-1)%(treeOrder-1)==0 ?  0: (treeOrder-1)- (length-1)%(treeOrder-1);
    for (int i =0; i<dummy;i++){
        heap.push (new HuffmanNode('\0',0,timestamp));
        timestamp+=1;
    }
    if (heap.size()==1){
        root = heap.pop();
        return;
    }
    // Kết hợp các node có tần số nhỏ nhất thành các node cha
    while (heap.size() > 1) {
        XArrayList<HuffmanNode*> new_child;
        int total_freq = 0;
        for (int i = 0; i < treeOrder && !heap.empty(); i++) {
            if (heap.empty()) {
                break;
            }
            HuffmanNode* node = heap.pop();
            new_child.add(node);
            total_freq += node->freq;
        }
        if (new_child.size() > 1) {
            HuffmanNode* parent = new HuffmanNode(total_freq, new_child, timestamp);
            timestamp++;
            heap.push(parent);
        }
    }

    // Lấy node gốc
    root = heap.pop();
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    //TODO
    if (root == nullptr) return;
    if (root->children.empty() && root->symbol != '\0') {
        table.put(root->symbol, "0");
        return;
    }
    
    recursion_lambda(root, "", table);
    
}

template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    //TODO
    string result="" ;
    HuffmanNode* node = root;
    if (root == nullptr || huffmanCode.empty()) return "";
    
    HuffmanNode* current = root;
    for (char c : huffmanCode) {
        int index = fromHexDigit(c);
        if (index < 0 || index >= current->children.size()) 
            return ""; // Mã không hợp lệ
            
        current = current->children.get(index);
        
        if (current->children.empty()) {
            if (current->symbol=='\0') {
                current = root;
                continue;
            }
            result += current->symbol;
            current = root; // Reset về gốc
        }
    }
    return result;
    

    

   
}

template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    //TODO
    invManager = manager;
    huffmanTable = new xMap<char,string>(xMap<char,string>::simpleHash,0.75f, nullptr, nullptr, nullptr, nullptr);
    tree = new HuffmanTree<treeOrder>();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    //TODO
    delete huffmanTable;
    delete tree;
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    //TODO
    xMap<char,int> freqTable(xMap<char,int>::simpleHash,0.75f, nullptr, nullptr, nullptr, nullptr);
    for (int i = 0; i< invManager->size(); i++){
        List1D<InventoryAttribute> attri = invManager->getProductAttributes(i);
        int qty = invManager->getProductQuantity(i);
        string name = invManager->getProductName(i);
        string ProdString = productToString(attri,name);//+to_string(qty);
        for (size_t j = 0; j<ProdString.size();j++){
            if (freqTable.containsKey(ProdString[j])){
                freqTable.put(ProdString[j],freqTable.get(ProdString[j])+1);
            }
            else {
                freqTable.put(ProdString[j],1);
            }
        }
    }
    XArrayList<pair<char,int>> symbolsFreq; // tao xarray de them vao build.
    DLinkedList<char> char_list= freqTable.keys(); // keylist cua freqTable
    for (char c:char_list){
        symbolsFreq.add(std::pair<char, int>(c, freqTable.get(c)));
    }

    tree->build(symbolsFreq);
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable() {
    DLinkedList<char> keys = huffmanTable->keys();
    for (char ch : keys) {
        std::cout << "'" << ch << "' : " << huffmanTable->get(ch) << std::endl;
    }
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    stringstream ss;
    ss<<name<<":";
    
    for (int i =0; i<attributes.size();i++){
        InventoryAttribute attri = attributes.get(i);
        if (i!=0) ss<<", ";
        ss<<"("<<attri.name<<":"<< to_string(attri.value)<<")";
    }
    
    return ss.str();
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    string product_s = productToString(attributes,name);
    string result; //huffmanCode
    for (char c: product_s){
            result+=huffmanTable->get(c);
    }
    
    return result;//huffmanCode
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput)
{
    //TODO
    
    string decodeStr = tree->decode(huffmanCode);
    if (decodeStr.empty()) {
        return "";
    }
    size_t decode_size = decodeStr.size();
    size_t findName = decodeStr.find(":");
    nameOutput= decodeStr.substr(0, findName);
    if (findName==decode_size-1) return decodeStr;
    findName+=1;
    
    while (findName<decode_size){
        if (findName >= decode_size || decodeStr[findName] != '(') {
            break; // Chuỗi không hợp lệ hoặc kết thúc
        }
        findName+=1;
        InventoryAttribute attri("",0.0);
        size_t find2cham = decodeStr.find(":", findName);
        attri.name = decodeStr.substr(findName,find2cham-findName);
        find2cham++;
        size_t findclose = decodeStr.find(")",find2cham);
        string soluong = decodeStr.substr(find2cham,findclose-find2cham);
        attri.value = std::stod(soluong);
        attributesOutput.add(attri);
        findclose+=3;
        findName = findclose;
    }
    

    return decodeStr;
    /*string decodeStr = tree->decode(huffmanCode);
    if (decodeStr.empty()) {
        return "";
    }
    
    // Clear output parameters
   

    // Parse name
    size_t colonPos = decodeStr.find(':');
    if (colonPos == string::npos) {
        return ""; // Invalid format
    }
    nameOutput = decodeStr.substr(0, colonPos);
    
    // Parse attributes
    size_t start = colonPos + 1;
    while (start < decodeStr.size()) {
        size_t openParen = decodeStr.find('(', start);
        if (openParen == string::npos) break;
        
        size_t colon = decodeStr.find(':', openParen);
        if (colon == string::npos) break;
        
        size_t closeParen = decodeStr.find(')', colon);
        if (closeParen == string::npos) break;

        string attrName = decodeStr.substr(openParen + 1, colon - openParen - 1);
        string valueStr = decodeStr.substr(colon + 1, closeParen - colon - 1);
        
        try {
            // Convert to double with exactly 6 decimal places
            size_t dotPos = valueStr.find('.');
            if (dotPos != string::npos) {
                // Ensure exactly 6 decimal places
                size_t decimalPlaces = valueStr.length() - dotPos - 1;
                if (decimalPlaces < 6) {
                    valueStr.append(6 - decimalPlaces, '0');
                } else if (decimalPlaces > 6) {
                    valueStr = valueStr.substr(0, dotPos + 7); // 6 decimal + dot
                }
            } else {
                // If no decimal point, add .000000
                valueStr += ".000000";
            }
            
            double value = stod(valueStr);
            attributesOutput.add(InventoryAttribute(attrName, value));
        } catch (...) {
            // Handle conversion error
            break;
        }
        
        start = closeParen + 1;
        // Skip comma and space if present
        while (start < decodeStr.size() && (decodeStr[start] == ',' || decodeStr[start] == ' ')) {
            start++;
        }
    }

    return decodeStr;*/
}
