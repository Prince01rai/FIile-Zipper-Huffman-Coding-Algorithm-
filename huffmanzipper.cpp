#include <bits/stdc++.h>
using namespace std;

// Huffman Tree Node
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}
};

// Min-Heap comparison
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Generate Huffman Codes
void generateCodes(Node* root, string code, unordered_map<char,string> &huffCode) {
    if (!root) return;
    if (!root->left && !root->right) {
        huffCode[root->ch] = code;
    }
    generateCodes(root->left, code + "0", huffCode);
    generateCodes(root->right, code + "1", huffCode);
}

// Build Huffman Tree
Node* buildHuffmanTree(unordered_map<char,int> &freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto &pair : freq) {
        pq.push(new Node(pair.first, pair.second));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* merged = new Node('\0', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        pq.push(merged);
    }
    return pq.top();
}

// Write compressed file
void compressFile(string inputFile, string outputFile,
                  unordered_map<char,string> &huffCode) {
    ifstream in(inputFile, ios::binary);
    ofstream out(outputFile, ios::binary);

    string encoded = "";
    char ch;
    while (in.get(ch)) {
        encoded += huffCode[ch];
    }

    // Write as bytes
    int extraBits = 8 - (encoded.size() % 8);
    if (extraBits != 8) {
        encoded.append(extraBits, '0');
    }

    out.put((char)extraBits); // store padding info

    for (int i = 0; i < encoded.size(); i += 8) {
        bitset<8> byte(encoded.substr(i, 8));
        out.put((char)byte.to_ulong());
    }

    in.close();
    out.close();
}

// Read compressed file & decode
void decompressFile(string compressedFile, string outputFile,
                    Node* root) {
    ifstream in(compressedFile, ios::binary);
    ofstream out(outputFile, ios::binary);

    int extraBits = in.get(); // padding info
    string bits = "";
    char byte;
    while (in.get(byte)) {
        bitset<8> b((unsigned char)byte);
        bits += b.to_string();
    }
    if (extraBits != 8) {
        bits.erase(bits.end() - extraBits, bits.end());
    }

    Node* curr = root;
    for (char bit : bits) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (!curr->left && !curr->right) {
            out.put(curr->ch);
            curr = root;
        }
    }

    in.close();
    out.close();
}

int main() {
    string inputFile = "speech.txt";
    string compressedFile = "output.huff";
    string decompressedFile = "decoded.txt";

    // Step 1: Read input file
    ifstream in(inputFile, ios::binary);
    if (!in.is_open()) {
        cout << "Error: Could not open speech.txt\n";
        return 1;
    }

    string text((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    // Step 2: Count frequencies
    unordered_map<char,int> freq;
    for (char ch : text) freq[ch]++;

    // Step 3: Build Huffman Tree
    Node* root = buildHuffmanTree(freq);

    // Step 4: Generate Huffman Codes
    unordered_map<char,string> huffCode;
    generateCodes(root, "", huffCode);

    cout << "Huffman Codes:\n";
    for (auto &pair : huffCode) {
        cout << pair.first << " : " << pair.second << "\n";
    }

    // Step 5: Compress File
    compressFile(inputFile, compressedFile, huffCode);
    cout << "\nFile compressed successfully → " << compressedFile << endl;

    // Step 6: Decompress File
    decompressFile(compressedFile, decompressedFile, root);
    cout << "File decompressed successfully → " << decompressedFile << endl;

    return 0;
}
