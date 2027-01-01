#include <bits/stdc++.h>
using namespace std;
bool fit(const string &s, const string &lim)
{
    if (s.size() != lim.size())
        return s.size() < lim.size();
    return s <= lim;
}
int main()
{
    string s;
    cin >> s;
    bool neg = s[0] == '-';
    int i = neg || s[0] == '+';
    while (i + 1 < (int)s.size() && s[i] == '0')
        ++i;
    s = s.substr(i);
    if (fit(s, neg ? "2147483648" : "2147483647"))
        cout << "INT";
    else if (fit(s, neg ? "9223372036854775808" : "9223372036854775807"))
        cout << "LONG";
    else
        cout << "BIG";
}
