#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    cin >> s;
    int x = 0, y = 0;
    bool printed = false;
    for (char c : s)
    {
        if (c >= '0' && c <= '9')
        {
            int d = c - '0';
            if (d >= x)
            {
                y = x;
                x = d;
            }
            else
                y = max(y, d);
        }
        else
        {
            if (y > 0)
                c = c - 'a' + 'A';
            cout << c;
            printed = true;
            if (x > 0)
                --x;
            if (y > 0)
                --y;
        }
    }
    if (!printed)
        cout << '-';
}
