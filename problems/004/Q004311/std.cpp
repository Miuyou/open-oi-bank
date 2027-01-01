#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a = -1, b = -1, x = 0, y = 0;
    cin >> n;
    while (n--)
    {
        int z;
        cin >> z;
        if (z > a)
        {
            b = a;
            y = x;
            a = z;
            x = 1;
        }
        else if (z == a)
            ++x;
        else if (z > b)
        {
            b = z;
            y = 1;
        }
        else if (z == b)
            ++y;
    }
    if (!a || x % 2 == 0)
        cout << 0;
    else if (x > 1)
        cout << 1LL * a * x;
    else if (b <= 0 || y % 2)
        cout << 1;
    else
        cout << b;
}
