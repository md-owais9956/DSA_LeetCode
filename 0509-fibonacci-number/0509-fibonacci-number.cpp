class Solution {
public:
    int fib(int n) {
        int zero = 0;
        int one = 1;
        int  sum = 1;
        if(n == 0 )return 0;
        if(n == 1)return 1;
        for(int i = 2; i <= n; i++){
            
            sum=zero + one;
            zero = one;
            one = sum;
            

        }
        return sum;
    }
};