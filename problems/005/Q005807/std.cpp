#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, s = 0;
    int c = 0;
    cin >> l >> r;
    for (int i = 1; i <= 9; ++i)
    {
        long long x = i;
        while (x <= r)
        {
            if (x >= l)
            {
                ++c;
                s = (s + x) % 998244353;
            }
            if (x > (r - i) / 10)
                break;
            x = x * 10 + i;
        }
    }
    cout << c << " " << s;
}
