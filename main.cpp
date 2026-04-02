#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

template <
    typename Type,
    typename Compare = std::less<Type>>  // нагромождать
void heapify(vector<Type>& arr, int i, int n, Compare compare = Compare()) {
  cout << n << " after current node = " << i << "||\n";
  int root = i;

  int left = 2 * i + 1;   // левое ребетё
  int right = 2 * i + 2;  // правое ребетё
  //left < n ,чтобы мы последние отсортированные элементы не учитывали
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

template <typename Type, typename Compare = std::less<Type>>  // Куча мусора
void buildHeap(vector<Type>& arr, Compare compare = Compare()) {
  int n = arr.size();  // нужно найти корень кучи, поэтому не пишу arr.size()-1 в случае, если
                       // правый крайний элемент дерева - будущий корень кучи, то найден не будет
  for (int i = n / 2; i >= 0; i--) {
    heapify(arr, i, n, compare);
  }
  for (int i = 0; i < (int)arr.size(); i++) {
    cout << arr[i] << " ";
  }
  cout << " \n";
  cout << "build ends \n";
}

template <typename Type, typename Compare = std::less<Type>>  // По умолчанию - возрастание?
void heapSort(vector<Type>& arr, Compare compare = Compare()) {
  buildHeap(arr, compare); //O(n)
  int n = arr.size() - 1;
  for (int i = n; i >= 0; i--) {
    swap(arr[0], arr[i]);
    n--;
    heapify(arr, 0, i, compare); //O(logn)
  }
}

bool customComp(int a, int b) {
  // first parameter should be greater than
  // second one (for decreasing order)
  return a > b;
}

bool customCompForPairs(pair<int, int> a, pair<int, int> b) {
  // first parameter should be greater than
  // second one (for decreasing order)
  return a.first > b.first;
}

int main() {
  cout << 3 / 2;
  cout << "\n";
  vector<int> myVec = {1, 3, 5, 7};
  for (int i = 0; i < (int)myVec.size(); i++) {
    cout << myVec[i] << " ";
  }
  cout << "\n";
  heapSort(myVec, customComp);
  for (int i = 0; i < (int)myVec.size(); i++) {
    cout << myVec[i] << " ";
  }
  /*
  cout << "\n";
  vector<pair<int, int>> myVec2 = {
      pair<int, int>{1, 15},
       pair<int, int>{4, 3},
       pair<int, int>{3, 4},
       pair<int, int>{2, 3}
  };
  for (int i = 0; i < (int)myVec2.size(); i++) {
    cout << myVec2[i].first << " " << myVec2[i].second << "||";
  }
  cout << "\n";
  heapSort(myVec2, customCompForPairs);

  for (int i = 0; i < (int)myVec2.size(); i++) {
    cout << myVec2[i].first << " " << myVec2[i].second << "||";
  }
   */
  return 0;
}