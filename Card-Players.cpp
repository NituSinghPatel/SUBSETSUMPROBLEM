#include <iostream>      // For input/output
#include <vector>        // For using vector containers
#include <unordered_set> // For storing unique (sx, sy) combinations
#include <string>        // For string operations
#include <cstdlib>       // For rand(), srand()
#include <ctime>         // For time() — to seed random number generator
#include <climits>       // For INT_MAX
#include <cmath>         // For abs()

using namespace std;

// Function to calculate sum of elements in a vector
int SUM(const vector<int> &v) {
    int total = 0;
    for (int num : v)
        total += num;
    return total;
}

// Function to find the index of the element in vector 'v' closest to 'k'
int GetClosestElementIndex(const vector<int> &v, int k) {
    int idx = -1;
    int diff = INT_MAX;
    for (int i = 0; i < v.size(); i++) {
        int currDiff = abs(v[i] - k);
        if (currDiff < diff) {
            diff = currDiff;
            idx = i;
        }
    }
    return idx;
}

// Function to get a random index from vector 'x' (for discarding or swapping)
int GetAppropriateDiscardIndex(const vector<int> &x) {
    if (x.empty())
        return -1;
    return rand() % x.size();  // Random index
}

// Function to calculate how much more is needed to reach the target
int GetRequirement(const vector<int> &x, int target) {
    int sum = SUM(x);
    return target - sum;
}

// The Card-Players' Algorithm implementation
vector<int> CP(vector<int> a, int target) {
    int n = a.size();
    unordered_set<string> sumList; // Used to avoid repeating same (sx, sy) states

    // Split the array roughly into two halves
    int t = (n / 2) + (n % 2);
    vector<int> x(a.begin(), a.begin() + t);
    vector<int> y(a.begin() + t, a.end());

    // Calculate initial sums
    int sx = SUM(x);
    int sy = SUM(y);
    int rc = 0;  // repetition counter

    // Helper function to make a unique key for (sx, sy)
    auto encode = [&](int sx, int sy) {
        return to_string(sx) + "," + to_string(sy);
    };

    // Repeat until we reach the target sum in x
    while (sx != target) {
        rc = 0;

        // Avoid infinite loop — check if we’ve already seen this (sx, sy)
        while (sumList.count(encode(sx, sy))) {
            rc++;

            // Randomly transfer one element from x to y or vice-versa
            if (rand() % 2 && !x.empty()) {
                int idx = rand() % x.size();
                y.push_back(x[idx]);
                sy += x[idx];
                sx -= x[idx];
                x.erase(x.begin() + idx);
            } else if (!y.empty()) {
                int idx = rand() % y.size();
                x.push_back(y[idx]);
                sx += y[idx];
                sy -= y[idx];
                y.erase(y.begin() + idx);
            }

            // If tried enough times, stop (FAILURE)
            if (rc == n)
                return {};
        }

        // Calculate what we still need to reach target
        int k = GetRequirement(x, target);

        // Find element in y that is closest to this requirement
        int cei = GetClosestElementIndex(y, k);

        if (cei != -1 && abs(y[cei] - k) <= abs(k)) {
            // Move element from y to x if it helps
            x.push_back(y[cei]);
            sx += y[cei];
            sy -= y[cei];
            y.erase(y.begin() + cei);
        } 
        else {
            // Otherwise, discard or adjust one element from x
            if (x.size() > 1) {
                int di = GetAppropriateDiscardIndex(x);
                if (di == -1)
                    return {};  // FAILURE
                y.push_back(x[di]);
                sx -= x[di];
                sy += x[di];
                x.erase(x.begin() + di);
            } else {
                // If x has only one element, try moving one from y to x
                if (!y.empty()) {
                    int idx = rand() % y.size();
                    x.push_back(y[idx]);
                    sx += y[idx];
                    sy -= y[idx];
                    y.erase(y.begin() + idx);
                }
            }
        }

        // Store this (sx, sy) to avoid revisiting same configuration
        sumList.insert(encode(sx, sy));
    }

    return x; // Return the subset whose sum equals target
}

// Main function to test the algorithm
int main() {
    srand(time(0));  // Initialize random seed

    // Input array and target value
    vector<int> a = {2, 4, 6, 8, 10, 12, 14};
    int X = 22;

    // Print the given input
    cout << "Input Array: ";
    for (int num : a)
        cout << num << " ";
    cout << "\nTarget Sum (X): " << X << endl;

    cout << "\n--- Running Card-Players’ Algorithm ---\n" << endl;

    // Call the Card-Players’ algorithm
    vector<int> subset = CP(a, X);

    // Output the result
    if (subset.empty()) {
        cout << "No subset found that matches the target sum.\n";
    } else {
        cout << "Subset found: ";
        for (int num : subset)
            cout << num << " ";
        cout << "\nSum = " << SUM(subset) << endl;
    }

    return 0;
}
