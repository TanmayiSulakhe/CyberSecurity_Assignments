#include <iostream>
#include <vector>
#include <string>
#include <bitset>
#include <cmath>
#include <algorithm>

using namespace std;
string sdes(char c){
    //convert char to 8 bit binary string
    bitset<8> b(c);
    cout << "Character: " << c << " in binary: " << b << endl;
    return b.to_string();
}
void printkey(bitset<10> key){
    cout << "Key: ";
    for(int i = 0; i <= 9; i++){
        cout << key[i];
    }
    cout << endl;
}

void printsubkey(bitset<8> key){
    cout << "SubKey: ";
    for(int i = 0; i <= 7; i++){
        cout << key[i];
    }
    cout << endl;
}

int main() {
    string plaintext;
    bitset<10> key;

    cout << "Enter plaintext: ";
    //cin should ignore spaces but how ?
    cin >> plaintext;
    
    cout << "Enter 10-bit key: ";
    cin >> key;
    cout << "Plaintext: " << plaintext << endl;
    printkey(key);
    //generate key
    //3 5 2 7 4 10 1 9 8 6 let this be the permutation for key generation
    vector<int> key_permutation = {3, 5, 2, 7, 4, 0, 1, 9, 8, 6};  
    bitset<10> permuted_key;
    
    for(int i = 0; i < 10; i++){
        cout<<key_permutation[i]<<" : "<<key[key_permutation[i]]<<endl;
        permuted_key[i] = key[key_permutation[i]];
        
    }
    cout << "Permuted Key: ";
    printkey(permuted_key);
    //Left circular shift by 1 bit on each half.
    // 1 2 3 4 5 | 6 7 8 9 10
    // 2 3 4 5 1 | 7 8 9 10 6
    for(int i = 0; i < 5; i++){
        key[i] = permuted_key[(i + 1) % 5];
        key[i + 5] = permuted_key[((i + 1) % 5) + 5];
    }

    printkey(key);

    //compression permutation to get K1
    // 6 3 7 4 8 5 10 9
    vector<int> compression_permutation = {5, 2, 6, 3, 7, 4, 9, 8};
    bitset<8> K1;
    for(int i = 0; i < 8; i++){
        K1[i] = key[compression_permutation[i]];
    }
    printsubkey(K1);


    // Left circular shift by 2 bit on each half from key (after 1st shift)
    bitset<8> K2;      
    for(int i = 0; i < 5; i++){
        key[i] = permuted_key[(i + 2) % 5];
        key[i + 5] = permuted_key[((i + 2) % 5) + 5];
    }
                                                                                                                                            
    for(int i = 0; i < 8; i++){
        K2[i] = key[compression_permutation[i]];
    }
    printsubkey(K2);
    for(char c : plaintext){
        string binary = sdes(c);
        //2 6 3 1 4 8 5 7 apply initial permutation to this 
        vector<int> initial_permutation_main = {2 ,6 ,3 ,1 ,4 ,8 ,5 ,7};

        //process each 8 bit block with sdes
    }
    //divide paintext into blocks of 8 bits
    return 0;
}