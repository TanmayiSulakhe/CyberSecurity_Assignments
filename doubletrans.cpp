#include <bits/stdc++.h>
using namespace std;

// Build permutation from keyword: each position gets rank in ascending order
vector<int> buildKey(const string &key) {
    int n = key.size();
    vector<pair<char,int>> temp;
    for (int i=0; i<n; i++) temp.push_back({key[i], i});
    sort(temp.begin(), temp.end());

    vector<int> perm(n);
    for (int rank=0; rank<n; rank++) {
        perm[temp[rank].second] = rank;
    }
    return perm;
}

// Apply column transposition
vector<vector<char>> applyColTrans(const vector<vector<char>> &matrix, const vector<int> &colKey) {
    int rows = matrix.size();
    int cols = matrix[0].size();
    vector<vector<char>> out(rows, vector<char>(cols));
    for (int r=0; r<rows; r++) {
        for (int c=0; c<cols; c++) {
            int newPos = colKey[c];
            out[r][newPos] = matrix[r][c];
        }
    }
    return out;
}


int main() {
    string message = "WEAREDISCOVEREDRUN"; // example message
    string colKeyStr = "tip";
    string rowKeyStr = "bit";

    int cols = colKeyStr.size();
    int rows = (message.size() + cols - 1) / cols;

    // Pad message
    while (message.size() < rows * cols) message.push_back('X');

    // Fill into matrix row by row
    vector<vector<char>> matrix(rows, vector<char>(cols));
    int k=0;
    for (int r=0; r<rows; r++) {
        for (int c=0; c<cols; c++) {
            matrix[r][c] = message[k++];
        }
    }

    // Build keys
    vector<int> colKey = buildKey(colKeyStr);
    vector<int> rowKey = buildKey(rowKeyStr);

    // First transposition (columns)
    auto afterCols = applyColTrans(matrix, colKey);

    // Second transposition (rows)
    auto afterRows = applyColTrans(afterCols, rowKey);

    // Read ciphertext row by row
    string ciphertext;
    for (int r=0; r<rows; r++)
        for (int c=0; c<cols; c++)
            ciphertext.push_back(afterRows[r][c]);

    cout << "Plaintext : " << message << "\n";
    cout << "Ciphertext: " << ciphertext << "\n";
}
