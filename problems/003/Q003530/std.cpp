#include <bits/stdc++.h>
using namespace std;
bool check(const string &s)
{
    int v = 0;
    for (char c : s)
    {
        v += c == '(' ? 1 : -1;
        if (v < 0)
            return false;
    }
    return v == 0;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size(), l = -1, r = -1;
    int k = n / 2 - count(s.begin(), s.end(), '(');
    for (int i = 0; i < n; ++i)
    {
        if (s[i] != '?')
            continue;
        if (k > 0)
        {
            k--;
            l = i;
            s[i] = '(';
        }
        else
        {
            if (r == -1)
                r = i;
            s[i] = ')';
        }
    }
    if (!check(s))
        cout << "NONE";
    else if (l == -1 || r == -1)
        cout << "ONE";
    else
    {
        swap(s[l], s[r]);
        cout << (check(s) ? "MANY" : "ONE");
    }
}
