#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a = INT_MIN, b = INT_MIN, x = 0, y = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int s;
        cin >> s;
        if (s > a)
        {
            b = a;
            y = x;
            a = s;
            x = 1;
        }
        else if (s == a)
            ++x;
        else if (s > b)
        {
            b = s;
            y = 1;
        }
        else if (s == b)
            ++y;
    }
    if (y == 0)
        cout << "NONE";
    else
        cout << b << ' ' << y;
}
