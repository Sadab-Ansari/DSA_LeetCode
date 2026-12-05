class Solution {
public:
    string resultingString(string s) {
        string st;  // using a string as a stack
        for (char c : s) {
            if (!st.empty()) {
                int d = abs(st.back() - c);
                if (d == 1 || d == 25) {  // adjacent letters, or 'a'/'z' wrap-around
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }
        return st;
    }
};