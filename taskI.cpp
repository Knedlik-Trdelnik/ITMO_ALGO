#include <algorithm>
#include <iostream>
#include <list>
#include <queue>
#include <set>
using namespace std;

int main() {
  int n = 0;
  size_t k = 0;
  int p = 0;
  int buf = 0;
  int cntOfActions = 0;
  cin >> n >> k >> p;
  set<int> floor;
  vector<queue<int>> arr(n + 1);
  queue<int> future;
  set<pair<int, int>> carsAndFarPos;
  for (int i = 0; i < p; i++) {
    cin >> buf;
    if (floor.size() < k and floor.count(buf) == 0) {
      floor.insert(buf);
      cntOfActions++;
      continue;
    }

    future.push(buf);
    arr[buf].push(i);  // arr[номерМашини].добавить в очередь позицию
  }

  for (size_t i = 1; i < arr.size(); i++) {
    arr[i].push(-1);  // в случае, если машина дальше встречаться не будет, то у нее будет позиция
    if (floor.count(i) == 1) {
      carsAndFarPos.insert({arr[i].front(), i});  // немного статистики
    }
  }

  /*
  for (int numbers : floor) {
    cout << numbers << " ";
  }
  cout << "\n";
  for (size_t i = 1; i < arr.size(); i++) {
    cout << i << ": " << arr[i].front() << "\n ";
  }
  cout << cntOfActions << "-actions\n";


  for (pair<int, int> pair1 : carsAndFarPos) {
    cout << pair1.first << " " << pair1.second << "|||";
  }
  cout << "\n";
  cout << "\n";
  cout << "\n";
   */
  while (!future.empty()) {
    int childDesire = future.front();

    future.pop();

    if (floor.count(childDesire) > 0) {  // машинка уже на полу- ничего не трогаем,кроме статистики
      carsAndFarPos.erase({arr[childDesire].front(), childDesire});
      arr[childDesire].pop();
      carsAndFarPos.insert({arr[childDesire].front(), childDesire});
      continue;
    }
    arr[childDesire].pop();

    /*
    cout << "childDesire: " << childDesire << "\n";
    cout << "floor ";
    for (int numbers : floor) {
      cout << numbers << " ";
    }
    cout << "\n";
    for (size_t i = 1; i < arr.size(); i++) {
      cout << i << ": " << arr[i].front() << "\n ";
    }
    cout << "\n";
    for (pair<int, int> pair1 : carsAndFarPos) {
      cout << pair1.first << " " << pair1.second << "|||";
    }
    cout << "\n";
     */

    int carThatFarFarAway = 0;

    if (prev(carsAndFarPos.rend())->first == -1) {
      carThatFarFarAway = prev(carsAndFarPos.rend())->second;
    } else {
      carThatFarFarAway = prev(carsAndFarPos.end())->second;
    }

    if (carThatFarFarAway != 0) {
      floor.erase(carThatFarFarAway);
      floor.insert(childDesire);

      carsAndFarPos.erase({arr[carThatFarFarAway].front(), carThatFarFarAway});
      carsAndFarPos.insert({arr[childDesire].front(), childDesire});
      cntOfActions++;
      continue;
    }
  }
  cout << cntOfActions;
  return 0;
}
/*
4 2 10
1
2
3
1
4
2
3
4
1
2
 */