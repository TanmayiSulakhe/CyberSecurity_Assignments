#include<iostream>
#include<vector>
#include<string>

using namespace std;

bool chkgcd(int a, int m) {
    //check if gcd = 1
    int r;
    if(m > a){
        int temp = m;
        m = a;
        a = temp;
    }
    while(m != 0){
        r = a % m;
        a = m;
        m = r;
    }
    cout << "gcd is " << a << endl;
    return (a == 1);
}

int findModInverse(int a, int m) {
    if(!chkgcd(a,m)){
        cout<<"gcd is not 1"<<endl;
        return -1;
    }
    // Extended Euclidean Algorithm to find modular inverse
    int r = a % m;
    if((a * r) -1 % m == 0){
        return r;
    }
    else{
        int x0 = 0, x1 = 1;
        int m0 = m;
        while (a > 1) {
            // q is quotient
            int q = a / m;
            int t = m;

            // m is remainder now, process same as Euclid's algorithm
            m = a % m, a = t;
            t = x0;

            x0 = x1 - q * x0;
            x1 = t;
        }

        // Make x1 positive
        if (x1 < 0)
            x1 += m0;

        return x1;
    }

    return -1;
}

int main(){
  
    vector<int> allbi;
    vector<int> allni;
    bool ex=true;
    int N = 1;
    do{
        cout<<"enter 1 to add input"<<endl;
        cout<<"enter 2 to stop input"<<endl;
        int n;
        cin>>n;
        if(n==1){
            cout<<"enter bi and ni"<<endl;
            int bi,ni;
            cin>>bi>>ni;
            allbi.push_back(bi);
            allni.push_back(ni);
            N*=ni;
        }
        else if(n==2){
            ex=false;
        }
        else{
            cout<<"invalid input"<<endl;
        }
    }while(ex);

    //i have N , and bi

    for(int i=0;i<allni.size();i++){
        allni[i]=N/allni[i];
    }
    int summation=0;
    vector<int> allyi;
    for(int i=0;i<allni.size();i++){
        int yi=findModInverse(allni[i],allbi[i]);
        allyi.push_back(yi);
        summation+=allbi[i]*allni[i]*allyi[i];
    }

    cout<<"x is "<<summation%N<<endl;
    return 0;
}