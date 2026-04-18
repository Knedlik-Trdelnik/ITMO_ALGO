#include <iostream>
#include <map>
#include <sstream>
#include <string>

using namespace std;

struct DIR {
  string origName;
  map<string, DIR*> children;
  int dephCnt;

  DIR(string name, int value) {
    origName = name;
    dephCnt = value;
  }

  DIR* getDir(string name) {
    if (children.find(name) == children.end()) {
      DIR* newDir = new DIR(name, dephCnt + 1);

      children[name] = newDir;
      return children[name];
    } else {
      return children[name];
    }
  }

  void printDIRS() {
    for (const auto& [k, d] : children) {
      for (int j = 0; j < dephCnt; j++) {
        cout << " ";
      }
      cout << k << "\n";
      d->printDIRS();
    }
  }
};

int main() {
  DIR slash("\\", 0);
  string s;
  int n;
  cin >> n;
  for (int i = 0; i < n; i++) {
    DIR* currentDIR = &slash;
    string partOfPath;
    cin >> s;
    stringstream ss(s);
    // cout << s << "\n";
    // cout << "Cur dir = " << currentDIR->origName << "\n";
    while (getline(ss, partOfPath, '\\')) {
      // cout << partOfPath << "\n";
      currentDIR = currentDIR->getDir(partOfPath);
      // cout << "Cur dir = " << currentDIR->origName << "\n";
    }
  }
  slash.printDIRS();
  return 0;
}