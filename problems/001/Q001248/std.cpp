#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    getline(cin, s);
    int l = 0, r = (int)s.size() - 1;
    while (l < r)
    {
        if (!isalpha(s[l]))
            ++l;
        else if (!isalpha(s[r]))
            --r;
        else if (tolower(s[l]) != tolower(s[r]))
        {
            cout << l + 1 << " " << r + 1;
            return 0;
        }
        else
        {
            ++l;
            --r;
        }
    }
    cout << "0 0";
}
