#include<bits/stdc++.h>
using namespace std;


int main(){

    vector<int> arr = {1,2,3,4,5};
    int n = arr.size();

    int l = 0, r = n - 1;
    int target = 4;

    while (l <= r) {
        int mid = (l + r) / 2;

        if (arr[mid] == target) {
            cout << "success";
            break;
        }
        else if (arr[mid] < target) {
            l = mid + 1; 
                }
        else {
            r = mid - 1; 
        }
    }
}