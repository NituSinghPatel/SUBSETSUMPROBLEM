#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Binary Search function
int binarySearch(vector<int>& e, int target, int low, int high) {
    while (low <= high) {
        int mid = (low + high) / 2;
        if (e[mid] == target)
            return 1;   // found
        else if (e[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;  // not found
}

// Display subset
void display(vector<int>& s) {
    cout << "Subset found with target sum X: ";
    for (int val : s)
        cout << val << " ";
    cout << endl;
}

// Ads Algorithm
void ads(vector<int>& e, int X) {
    int n = e.size();
    int flag = -1;

    for (int i = 0; i < n - 1; i++) {
        int sum = 0;
        for (int j = i; j < n - 1; j++) {
            sum += e[j];
            int c = X - sum;

            if (c > e[j]) {
                flag = binarySearch(e, c, j, n - 1);
                if (flag == 1) {
                    vector<int> s;
                    for (int k = i; k <= j; k++)
                        s.push_back(e[k]);
                    s.push_back(c);
                    display(s);
                    return;  // stop after finding one subset
                }
            } else
                break;
        }
    }

    if (flag == -1)
        cout << "No subset found." << endl;
}

// Main function
int main() {
    vector<int> e = {2, 4, 6, 8, 10, 12, 14};  // Sorted positive integers
    int X = 22;  // Target sum

    cout << "Input set: ";
    for (int val : e)
        cout << val << " ";
    cout << "\nTarget sum (X): " << X << endl << endl;

    ads(e, X);

    return 0;
}
