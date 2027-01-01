#include <bits/stdc++.h>
using namespace std;
bool blank(char c)
{
    return c == '_' || c == '#';
}
int main()
{
    int n, q, p = 0;
    string s, ops;
    cin >> n >> q >> s >> ops;
    for (char c : ops)
    {
        if (c == 'W')
            while (p < n && blank(s[p]))
                ++p;
        if (p == n)
        {
            cout << "-1\n";
            continue;
        }
        int start = p;
        if (c == 'W')
            while (p < n && !blank(s[p]))
                ++p;
        else
            while (p < n && s[p] != '#')
                ++p;
        cout << p - start << '\n';
        if (c == 'L' && p < n)
            ++p;
    }
}
