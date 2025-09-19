#include<iostream>
#include<string>

using namespace std;

int main(){
    cout<<"ceaser cypher encryption decryption\n1.Encrypt\n2.decrypt\n3.exit"<<endl;
    int op;
    
    do{
        cout << "Enter your option: ";
        cin >> op;
        if(op == 1){
            string s;
            cout << "Enter the string to encrypt: ";
            cin.ignore(); 
            cin >> s;
            for (int i = 0; i < s.length(); i++) {
                if (s[i] >= 'a' && s[i] <= 'z') {
                    s[i] = (s[i] - 'a' + 3) % 26 + 'a';
                } else if (s[i] >= 'A' && s[i] <= 'Z') {
                    s[i] = (s[i] - 'A' + 3) % 26 + 'A';
                }
            }
            cout << s << endl;
        }

        else if(op == 2){
            string s2;
            cout << "Enter the string to decrypt: ";
            cin.ignore(); 
            cin >> s2;
            for (int i = 0; i < s2.length(); i++) {
                if (s2[i] >= 'a' && s2[i] <= 'z') {
                    s2[i] = (s2[i] - 'a' - 3) + 'a';
                    if (s2[i] < 'a')  
                    {
                        s2[i] += 26;  
                    } 
                } else if (s2[i] >= 'A' && s2[i] <= 'Z') {
                    s2[i] = (s2[i] - 'A' - 3) + 'A';
                    if (s2[i] < 'A')  
                    {
                        s2[i] += 26; 
                    } 
                }
            }

            cout << s2 << endl;
        }
        else if(op == 3){
            cout << "Exiting..." << endl;
        }

        else{
            cout << "Invalid option. Please try again." << endl;
        }

    }while (op != 3);
    

    return 0;
}