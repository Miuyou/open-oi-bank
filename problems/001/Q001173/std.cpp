#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x;
    int c = 0, d = 0;
    cin >> x;
    while (x > 0)
    {
        if (x % 3 == 0)
        {
            x /= 3;
            ++c;
        }
        else
        {
            --x;
            ++d;
        }
    }
    cout << c + d + 1 << ' ' << c << ' ' << d;
}
