#include <bits/stdc++.h>
using namespace std;
int main()
{
    int y, m, d, last;
    cin >> y >> m >> d;
    switch (m)
    {
    case 4:
    case 6:
    case 9:
    case 11:
        last = 30;
        break;
    case 2:
        if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
            last = 29;
        else
            last = 28;
        break;
    default:
        last = 31;
    }
    if (++d > last)
    {
        d = 1;
        if (++m > 12)
        {
            m = 1;
            ++y;
        }
    }
    cout << y << ' ' << m << ' ' << d;
}
