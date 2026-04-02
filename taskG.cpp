#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
using namespace std;

template <typename Type, typename Compare = std::less<Type>>
void heapify(vector<Type>& arr, int i, int n, Compare compare = Compare()) {
  int root = i;

  int left = 2 * i + 1;
  int right = 2 * i + 2;

  if ((left < n) and compare(arr[left], arr[root])) {
    root = left;
  }

  if ((right < n) and compare(arr[right], arr[root])) {
    root = right;
  }

  if (root != i) {
    swap(arr[i], arr[root]);
    heapify(arr, root, n, compare);
  }
}

template <typename Type, typename Compare = std::less<Type>>
void buildHeap(vector<Type>& arr, Compare compare = Compare()) {
  int n = arr.size();

  for (int i = n / 2; i >= 0; i--) {
    heapify(arr, i, n, compare);
  }
}

template <typename Type, typename Compare = std::less<Type>>
void heapSort(vector<Type>& arr, Compare compare = Compare()) {
  buildHeap(arr, compare);
  int n = arr.size() - 1;
  for (int i = n; i >= 0; i--) {
    swap(arr[0], arr[i]);
    n--;
    heapify(arr, 0, i, compare);
  }
}

bool customComp(pair<int, int> a, pair<int, int> b) {
  return a.first < b.first;
}

int main() {
  string str;
  cin >> str;
  vector<int> weights(26);
  vector<pair<int, char>> lettersWithWeights;
  map<char, int> herz;
  for (int i = 0; i < 26; i++) {
    cin >> weights[i];
  }

  for (size_t i = 0; i < str.size(); i++) {
    herz[str[i]]++;
  }
  for (int i = 0; i < 26; i++) {
    if (herz[i + 'a'] > 1) {
      lettersWithWeights.push_back({weights[i], i + 'a'});
    }
  }
  heapSort(lettersWithWeights, customComp);
  int left = 0;
  int right = str.size() - 1;
  string answer(str.length(), ' ');
  for (size_t i = 0; i < lettersWithWeights.size(); i++) {
    char letter = lettersWithWeights[i].second;
    answer[left++] = letter;   // s
    answer[right--] = letter;  // sl    ls
    herz[letter] -= 2;
  }
  for (auto& [k, v] : herz) {
    while (v) {
      answer[left++] = k;
      v--;
    }
  }
  cout << answer;
  return 0;
}