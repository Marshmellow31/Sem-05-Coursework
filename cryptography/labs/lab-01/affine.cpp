#include<iostream>
#include<string>

using namespace std;


string AffineEncrypt(string text, int a, int b){
  string result = "";

  for(char c : text){
    if(c >= 'A' && c <= 'Z'){
      result += (a * (c - 'A') + b) % 26 + 'A';
    }else if(c >= 'a' && c <= 'z'){
      result += (a * (c - 'a') + b) % 26 + 'a';
    }else{
      result += c;
    }
  }
    return result;
}

int modInverse(int a) {
    for(int i = 0; i < 26; i++) {
        if((a * i) % 26 == 1) {
            return i;
        }
    }

    return -1;
}

string AffineDecrypt(string text, int a, int b) {

    string result = "";

    int inverse = modInverse(a);

    for(char c : text) {

        if(c >= 'A' && c <= 'Z') {
            result += (inverse * (c - 'A' - b + 26)) % 26 + 'A';
        }
        else if(c >= 'a' && c <= 'z') {
            result += (inverse * (c - 'a' - b + 26)) % 26 + 'a';
        }
        else {
            result += c;
        }
    }

    return result;
}

int main(){
  string text;
  int a, b;

  cout << "Enter Text :";
  getline(cin, text);

  cout << "Enter a :";
  cin >> a;

  cout << "Enter b :";
  cin >> b;

  string encrypted = AffineEncrypt(text, a,b);
  cout <<  "Encrypted: " << encrypted << endl;
  cout << "Decrypted: " << AffineDecrypt(encrypted, a,b) << endl;

}
