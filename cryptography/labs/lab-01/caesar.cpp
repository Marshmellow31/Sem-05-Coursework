#include<iostream>
#include<string>

using namespace std;


string CaesarEncrypt(string text, int key){
  string result = "";

  for(char c : text){
    if(c >= 'A' && c <= 'Z'){
      result += (c - 'A' + key) % 26 + 'A';
    }else if(c >= 'a' && c <= 'z'){
      result += (c - 'a' + key) % 26 + 'a';
    }else{
      result += c;
    }
  }
    return result;
}

string CaesarDecrypt(string text, int key){
  string result = "";
  for(char c : text){
      if(c >= 'A' && c <= 'Z'){
        result += (c - 'A' - key + 26) % 26 + 'A';
      }else if(c >= 'a' && c <= 'z'){
        result += (c - 'a' - key + 26) % 26 + 'a';
      }else{
        result += c;
      }
    }
    return result;
}

int main(){
  string text;
  int key;

  cout << "Enter Text :";
  getline(cin, text);

  cout << "Enter Key :";
  cin >> key;

  string encrypted = CaesarEncrypt(text, key);
  cout <<  "Encrypted: " << encrypted << endl;
  cout << "Decrypted: " << CaesarDecrypt(encrypted, key) << endl;

}
