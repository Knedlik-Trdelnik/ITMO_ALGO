#include <iostream>
#include <vector>

using namespace std;

template<typename Type, typename Compare = std::less <Type>>
void heapify(vector <Type> &arr, int i, int n, Compare compare = Compare()) {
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

template<typename Type, typename Compare = std::less <Type>>
void buildHeap(vector <Type> &arr, Compare compare = Compare()) {
    int n = arr.size();

    for (int i = n / 2; i >= 0; i--) {
        heapify(arr, i, n, compare);
    }
}

template<typename Type, typename Compare = std::less <Type>>
void heapSort(vector <Type> &arr, Compare compare = Compare()) {
    buildHeap(arr, compare);
    int n = arr.size() - 1;
    for (int i = n; i >= 0; i--) {
        swap(arr[0], arr[i]);
        n--;
        heapify(arr, 0, i, compare);
    }
}

bool customComp(string a, string b) {
    return a + b < b + a;
}

int main() {
    string str;
    vector <string> arr;
    while (cin >> str) {
        if (!str.empty()) {
            if (str.back() == '\r') {
                str.pop_back();
            }
            arr.push_back(str);
        }
    }
    heapSort(arr, customComp);
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i];
    }

    return 0;
}