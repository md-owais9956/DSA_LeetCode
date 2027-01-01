class Solution {
public:
    void reverseString(vector<char>& s) {
        return rev(s,0);
    }
private:
    void rev(vector<char>& s, int index){
        if(index >= s.size()/2) return;
        swap(s[index],s[s.size()-index-1]);
        rev(s,index+1);

    }
};