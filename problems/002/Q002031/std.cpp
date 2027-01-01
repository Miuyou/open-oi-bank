#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long b;
    cin >> n >> b;
    long long pre = 0, hi = 0, up = -1, down = 0;
    bool ok = true;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        hi = max(hi, x);
        if (i > 1)
        {
            long long d = x - pre;
            if (d >= 0)
            {
                if (up != -1 && up != d)
                    ok = false;
                up = d;
            }
            else
            {
                if (down != 0 && down != d)
                    ok = false;
                down = d;
            }
        }
        pre = x;
    }
    if (!ok || hi >= b)
    {
        cout << "0 -1 -1";
        return 0;
    }
    long long l = hi + 1;
    if (n == 1)
        cout << (l + b) * (b - l + 1) / 2 << ' ' << l << " 0";
    else if (up >= 0 && down < 0)
    {
        long long m = up - down;
        if (m < l || m > b)
            cout << "0 -1 -1";
        else
            cout << 1 << ' ' << m << ' ' << up;
    }
    else
        cout << b - l + 1 << ' ' << l << ' ' << (up >= 0 ? up : l + down);
}
