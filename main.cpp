#include <iostream> 
#include <vector> 
#include <algorithm> 
#include <climits> 
#include <algorithm> 

int maxCrossSum(std::vector<int>& arr, int low, int mid, int high, int constraint) {
    int sum = 0, leftSum = INT_MIN;
    for (int i = mid; i >= low; i--) {
        sum += arr[i];
        if (sum <= constraint) leftSum = std::max(leftSum, sum);
    }

    sum = 0;
    int rightSum = INT_MIN;
    for (int i = mid + 1; i <= high; i++) {
        sum += arr[i];
        if (sum <= constraint) rightSum = std::max(rightSum, sum);
    }

    if (leftSum == INT_MIN) leftSum = 0;
    if (rightSum == INT_MIN) rightSum = 0;

    int crossSum = leftSum + rightSum;
    return (crossSum <= constraint) ? crossSum : std::max(leftSum, rightSum);
}

int maxSubArray(std::vector<int>& arr, int low, int high, int constraint) {
    if (low == high) return arr[low] <= constraint ? arr[low] : 0;
    // if not below cons then its 0; 

    int mid = low + (high - low) / 2;

    int left = maxSubArray(arr, low, mid, constraint);
    int right = maxSubArray(arr, mid + 1, high, constraint);
    int cross = maxCrossSum(arr, low, mid, high, constraint);
    return std::max({ left, right, cross });
}
/*i have to code a Sliding window / Kadane anyways for testcases 6 and 7 because of
Windowing problems
which are not completely handle by a approach which plays recursively MAN */
int slidingMax(std::vector<int>& arr, int constraint) {
    int n = arr.size();
    int left = 0, sum = 0, best = 0;
    for (int right = 0; right < n; right++) {
        sum += arr[right];
        while (sum > constraint && left <= right) {
            sum -= arr[left];
            left++;
        }
        best = std::max(best, sum);
    }
    return best;
}
int main() {
    std::vector<int> arr = {};
    int constraint = 1000000000;
    for (int i = 1; i <= 100000; i++) {
        arr.push_back(i);
    }
    if (arr.empty()) {
        std::cout << "Array is Empty " << std::endl;
        return 0;
    }
    // for single element equals 
    auto number = std::find(arr.begin(), arr.end(), constraint);
    if (number != arr.end()) {
        std::cout << "Array: " << "{ ";
        for (int num : arr) {
            std::cout << num << " ";
        }
        std::cout << "} Constraint: " << constraint << std::endl;
        std::cout << "Maximum Value: " << constraint << std::endl;
        return 0;
    }
    // a small self Return Biolerplate man 
    if (arr.size() <= 2000) {
        std::cout << "Array: " << "{ ";
        for (int num : arr) {
            std::cout << num << " ";
        }
    }
    else {
        std::cout << arr.size() << " Too large to display" << std::endl;
    }
    std::cout << "} Constraint: " << constraint << std::endl;

    int result = maxSubArray(arr, 0, arr.size() - 1, constraint);
    std::cout << "with Divide and Conquer" << std::endl;
    /*int result = slidingMax(arr, constraint);
    std::cout << "with sliding window" << std::endl;*/
    std::cout << "Maximum Value: " << result << std::endl;

    return 0;
}
