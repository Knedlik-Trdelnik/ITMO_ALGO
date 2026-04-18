#include <climits>
#include <iostream>
#include <vector>
using namespace std;

void buildTree(vector<int>& arr, vector<int>& tree, int v, int tl, int tr) {
  if (tl == tr) { //пока отрезок не сузится до 1 элемента
    tree[v] = arr[tl];
  } else {
    int tm = (tl + tr) / 2;
    buildTree(arr, tree, v * 2, tl, tm);
    buildTree(arr, tree, v * 2 + 1, tm + 1, tr);
    tree[v] = min(tree[v * 2], tree[v * 2 + 1]);
  }
}
//l - r - отрезок для поиска минимума tl и tr - рассматриваемый в данный момент отрезок
int getMin(vector<int>& tree, int l, int r, int v, int tl, int tr) {
  if (l <= tl and tr <= r) {
    return tree[v];
  }

  if (tr < l or r < tl) {
    return INT_MAX;
  }

  int tm = (tl + tr) / 2;
  int leftMin = getMin(tree, l, r, v * 2, tl, tm);
  int rightMin = getMin(tree, l, r, v * 2 + 1, tm + 1, tr);
  return min(leftMin, rightMin);
}

int main() {
  int n;
  int k;

  cin >> n >> k;
  vector<int> arr(n);
  for (int i = 0; i < n; i++) {
    cin >> arr[i];
  }
  vector<int> tree(n * 4 + 4);  // у дерева много потомков...
  // начинаем с индекса 1, чтобы было легче считать потомков
  buildTree(arr, tree, 1, 0, n - 1);

  for (size_t i = 0; i < tree.size(); i++) {
    cout << tree[i] << " ";
  }
  cout << "\n";
  int leftBorder = 0;
  int rightBorder = k - 1;
  while (rightBorder < n) {
    cout << getMin(tree, leftBorder, rightBorder, 1, 0, n - 1) << " ";
    leftBorder++;
    rightBorder++;
  }

  cout << n << " " << k << "\n";
  for (int i = 0; i < n; i++) {
    cout << arr[i] << " ";
  }
  /*
   7 3
   1 3 2 4 5 3 1
  */
  return 0;
}