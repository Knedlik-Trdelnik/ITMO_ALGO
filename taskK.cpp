#include <algorithm>
#include <iostream>
#include <list>
#include <map>
#include <set>
#include <unordered_map>
using namespace std;

#define ll long long

struct skill_issue {
  ll memorySize;
  ll fromWhichCell;
};

int main() {
  ll n = 0;
  ll m = 0;
  cin >> n >> m;
  unordered_map<ll, skill_issue>
      requestJournal;  // записываем номер запроса и кол-во занимаемых ячеек
  set<pair<ll, ll>> freeMemoryJournal;  // количество памяти <-> начало свободного блока
  set<pair<ll, ll>> InvFreeMemoryJournal;  // начало свободного блока <-> количество памяти
  freeMemoryJournal.insert({n, 1});  // СВОбодно с 1 ячейки. В блоке n свободных
  InvFreeMemoryJournal.insert({1, n});  // давайте договоримся, что нумерация с 1 ячейки, а не с 0
  /*
  for (pair<ll,ll> pair1: freeMemoryJournal) {
    cout << pair1.first << " " << pair1.second << " ";
  }
   */
  ll request = 0;
  for (ll j = 1; j < m + 1; j++) {
    /*
    cout << "cnt = " << j << endl;
    cout << "Current memory blocks" << endl;
    for (pair<ll, ll> pair1 : freeMemoryJournal) {
      cout << pair1.second << "<-->" << pair1.second + pair1.first - 1 << "||";
    }
    cout << endl;
    cout << "Current memory" << endl;
    for (pair<ll, ll> pair1 : freeMemoryJournal) {
      cout << pair1.first << "--" << pair1.second << "||";
    }
    cout << endl;
    cout << "Current InvMemory" << endl;
    for (pair<ll, ll> pair1 : InvFreeMemoryJournal) {
      cout << pair1.first << "-->" << pair1.second << "||";
    }
    cout << endl;
     */

    cin >> request;

    if (request > 0) {  // запрос на выделение памяти
      auto it = freeMemoryJournal.upper_bound({request, -15});
      if (it != freeMemoryJournal.end()) {
        pair<ll, ll> pr = *it;

        freeMemoryJournal.erase({pr.first, pr.second});
        InvFreeMemoryJournal.erase({pr.second, pr.first});
        requestJournal.insert({
            j, {request, pr.second}
        });
        cout << pr.second << "\n";
        if (pr.second + request - 1 <  // останетсся ли вообще место
            pr.first + pr.second - 1) {  // левая граница включительно т.е. 10 = 2 + 2 + 2 + 2 + 2
          freeMemoryJournal.insert({pr.first - request, pr.second + request});
          InvFreeMemoryJournal.insert({pr.second + request, pr.first - request});
        }

      } else {
        cout << -1 << "\n";
      }
      continue;
    } else {
      request = request * (-1);  // ну блин)))))))
      skill_issue information = requestJournal[request];
      if (information.fromWhichCell == 0 and information.memorySize == 0) {
        continue;
      }
      requestJournal.erase(request);
      freeMemoryJournal.insert({information.memorySize, information.fromWhichCell});
      InvFreeMemoryJournal.insert({information.fromWhichCell, information.memorySize});

      // надо объединить СВОбодные блоки - порыскать слева и справа от нашего

      pair<ll, ll> leftBlock;
      pair<ll, ll> ourNewBlock = {
          information.fromWhichCell, information.memorySize
      };  // нам важно найти соседей, а не искать по памяти
      pair<ll, ll> rightBlock;
      bool wasFoundLeft = false;
      bool wasFoundRight = false;

      auto it = InvFreeMemoryJournal.find({ourNewBlock});

      if (it != InvFreeMemoryJournal.end()) {
        auto nextIt = next(it);
        if (nextIt != InvFreeMemoryJournal.end()) {
          rightBlock = *nextIt;
          wasFoundRight = true;
        }

        if (it != InvFreeMemoryJournal.begin()) {
          auto prevIt = prev(it);
          leftBlock = *prevIt;
          wasFoundLeft = true;
        }
      }
      /*
      cout << "left sec" << leftBlock.second << endl;
      cout << "left first" << leftBlock.first << endl;
      cout << "our first " << ourNewBlock.first << endl;
      */
      if (leftBlock.second + leftBlock.first == ourNewBlock.first and wasFoundLeft) {
        InvFreeMemoryJournal.erase(leftBlock);
        InvFreeMemoryJournal.erase(ourNewBlock);
        freeMemoryJournal.erase({leftBlock.second, leftBlock.first});
        freeMemoryJournal.erase({ourNewBlock.second, ourNewBlock.first});
        freeMemoryJournal.insert({leftBlock.second + ourNewBlock.second, leftBlock.first});
        InvFreeMemoryJournal.insert({leftBlock.first, leftBlock.second + ourNewBlock.second});
        ourNewBlock = {leftBlock.first, leftBlock.second + ourNewBlock.second};
      }
      /*
      cout << "our sec" << ourNewBlock.second << endl;
      cout << "our first" << ourNewBlock.first << endl;
      cout << "right first " << rightBlock.first << endl;
      */
      if (ourNewBlock.second + ourNewBlock.first == rightBlock.first and wasFoundRight) {
        InvFreeMemoryJournal.erase(rightBlock);
        InvFreeMemoryJournal.erase(ourNewBlock);
        freeMemoryJournal.erase({rightBlock.second, rightBlock.first});
        freeMemoryJournal.erase({ourNewBlock.second, ourNewBlock.first});
        freeMemoryJournal.insert({ourNewBlock.second + rightBlock.second, ourNewBlock.first});
        InvFreeMemoryJournal.insert({ourNewBlock.first, ourNewBlock.second + rightBlock.second});
      }
    }
  }

  return 0;
}