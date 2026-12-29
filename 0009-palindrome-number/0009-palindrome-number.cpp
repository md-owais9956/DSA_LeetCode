class Solution {
public:
    bool isPalindrome(int x) {
        if( x<0 ) return false;

        int num = x;
        long long pal =0;
        while(num){
            int digit = num%10;
            pal = (pal*10) + digit;
            num/=10;
        }
        return pal==x;

    }
};