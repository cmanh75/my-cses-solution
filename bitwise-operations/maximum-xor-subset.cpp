#include <bits/stdc++.h>
using namespace std;

int sett[2000005], n;

//this solution gets from discussion
int findMaximumXOR(int arr[], int N) {
  
    int index = 0;
    for (int i = 31; i >= 0; i--) {
        int maxElement = INT_MIN;
        int maxIndex = index;
        // Find the maximum element with the current bit set starting from the current index
        for (int j = index; j < N; j++) {
            if (arr[j] & (1 << i) && arr[j] > maxElement) {
                maxIndex = j;
                maxElement = arr[j];
            }
        }
        // If no element with the current bit set is found, continue to the next bit
        if (maxElement == INT_MIN) continue;
        // Swap the maximum element with the element at the current index
        swap(arr[index], arr[maxIndex]);
        maxIndex = index;
        // Update other elements in the array to eliminate the common prefix
        for (int j = 0; j < N; j++) {
            if (arr[j] & (1 << i) && j != maxIndex) {
                arr[j] = arr[j] ^ maxElement;
            }
        }
        // Move to the next index
        index++;
    }
    // Calculate the XOR of all elements in the array to get the maximum XOR subset value
    int ans = 0;
    for (int i = 0; i < N; i++){
      ans ^= arr[i];
    }
    return ans;
}

// Driver code
int main() {
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> sett[i];
    }
    int n = sizeof(sett)/sizeof(sett[0]);
 
    cout << findMaximumXOR(sett,n);
}
