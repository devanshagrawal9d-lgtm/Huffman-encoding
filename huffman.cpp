#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

Node* buildTree(priority_queue<Node*, vector<Node*>, Compare>& minHeap) {
    while (minHeap.size() > 1) {
        Node* left = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();

        Node* parent = new Node('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        minHeap.push(parent);
    }
    return minHeap.top();
}

void generateCodes(Node* root, string code, map<char, string>& codes) {
    if (root == nullptr) return;

    if (root->left == nullptr && root->right == nullptr) {
        codes[root->ch] = code;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

string compress(string text, map<char, string>& codes) {
    string compressed = "";
    for (char c : text) {
        compressed += codes[c];
    }
    return compressed;
}

string decompress(string compressed, Node* root) {
    string result = "";
    Node* curr = root;
    for (char bit : compressed) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (curr->left == nullptr && curr->right == nullptr) {
            result += curr->ch;
            curr = root;
        }
    }
    return result;
}

int main() {
    string text;
    cout << "Enter text to compress: ";
    getline(cin, text);

    cout << "Original text: " << text << endl;
    // Step 1 - count frequency of each character
    map<char, int> freq;
    for (char c : text) {
        freq[c]++;
    }

    cout << "\nCharacter frequencies:" << endl;
    for (auto pair : freq) {
        cout << pair.first << " : " << pair.second << endl;
    }

    // Step 2 - build min heap
    priority_queue<Node*, vector<Node*>, Compare> minHeap;
    for (auto pair : freq) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    cout << "\nMin heap built with " << minHeap.size() << " nodes" << endl;

    // Step 3 - build huffman tree
    Node* root = buildTree(minHeap);
    cout << "\nHuffman tree built!" << endl;
    cout << "Root frequency: " << root->freq << endl;

    // Step 4 - generate codes
    map<char, string> codes;
    generateCodes(root, "", codes);

    cout << "\nHuffman codes:" << endl;
    for (auto pair : codes) {
        cout << pair.first << " : " << pair.second << endl;
    }

    // Step 5 - compress
    string compressed = compress(text, codes);
    cout << "\nOriginal:   " << text << endl;
    cout << "Compressed: " << compressed << endl;
    cout << "\nOriginal size:   " << text.size() * 8 << " bits" << endl;
    cout << "Compressed size: " << compressed.size() << " bits" << endl;

    // Step 5 - decompress
    string decompressed = decompress(compressed, root);
    cout << "\nDecompressed: " << decompressed << endl;
    cout << "Match: " << (text == decompressed ? "YES" : "NO") << endl;
    return 0;
}