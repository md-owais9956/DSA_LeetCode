// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 0;
        int right = n;
        int mid;
        while(left < right){
            mid = left+(right - left)/2;

            if(isBadVersion(mid)==true) right = mid;
            else if(isBadVersion(mid)==false){
                left = mid+1;
            }
        }
        return left;


    }
};