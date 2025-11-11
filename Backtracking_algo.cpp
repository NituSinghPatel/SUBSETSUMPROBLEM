#include <iostream>   // For input/output
#include <vector>     // For using vectors
#include <numeric>    // For accumulate() to get total sum

using namespace std;

/*
    Backtracking function (BT) for Subset Sum
    Parameters:
    - S: vector of positive integers (the set)
    - index: current index in S
    - target: remaining target sum
    - sumOfRest: sum of remaining elements (for pruning)
*/
bool BT(const vector<int>& S, int index, int target, int sumOfRest) {
    // Base condition: if we’ve processed all elements or impossible target
    if (index < 0 || target < 0 || target > sumOfRest)
        return false;

    // Optional optimization (from pseudocode): if target > totalSum/2, use symmetry
    int totalSum = sumOfRest + accumulate(S.begin(), S.begin() + index + 1, 0);
    if (target > totalSum / 2)
        target = totalSum - target;

    int currNum = S[index];

    // If current number itself equals target, or we have found target
    if (sumOfRest == target || currNum == target || target == 0)
        return true;

    // Include current number and check if solution exists
    if (BT(S, index - 1, target - currNum, sumOfRest - currNum))
        return true;

    // Otherwise, exclude current number
    return BT(S, index - 1, target, sumOfRest - currNum);
}

int main() {
    // Input data
    vector<int> S = {2, 4, 6, 8, 10, 12, 14};
    int target = 22;

    // Print input set and target
    cout << "Input Set: ";
    for (int num : S) cout << num << " ";
    cout << "\nTarget Sum: " << target << endl;

    // Compute sum of all elements
    int totalSum = accumulate(S.begin(), S.end(), 0);

    // Call BT algorithm
    bool found = BT(S, S.size() - 1, target, totalSum);

    // Output result
    cout << "\n--- Backtracking Algorithm (BT) Result ---\n";
    if (found)
        cout << "Subset with target sum " << target << " exists!" << endl;
    else
        cout << "No subset found that sums to " << target << "." << endl;

    return 0;
}
