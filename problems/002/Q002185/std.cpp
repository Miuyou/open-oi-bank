#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, t;
    long long e;
    cin >> s >> e;
    int d = -1;
    for (char c : s)
    {
        if (c == '.')
            d = t.size();
        else if (c >= '0' && c <= '9')
            t += c;
    }
    if (d < 0)
        d = t.size();
    int n = t.size(), i = 0;
    while (i < n && t[i] == '0')
        ++i;
    if (i == n)
    {
        cout << "0 0";
        return 0;
    }
    while (t.back() == '0')
        t.pop_back();
    if (s[0] == '-')
        cout << "-";
    cout << t[i];
    if (i + 1 < (int)t.size())
        cout << "." << t.substr(i + 1);
    cout << " " << e + d - i - 1;
}
