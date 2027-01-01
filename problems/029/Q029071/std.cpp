#include <bits/stdc++.h>
using namespace std;

int a[105], n, k, d;

void lights()
{
    int len = 1;
    cout << (len >= k);
    for (int i = 2; i <= n; ++i)
    {
        if (abs(a[i] - a[i - 1]) <= d)
            ++len;
        else
            len = 1;
        cout << (len >= k);
    }
    cout << '\n';
}

int main()
{
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    int bad = 1, good = 1, p = 0, j = 0, x = 0, y = 0;
    for (int i = 2; i <= n; ++i)
    {
        int diff = a[i] - a[i - 1];
        bad = diff <= d ? bad + 1 : 1;
        good = abs(diff) <= d ? good + 1 : 1;
        if (!p && bad != good)
        {
            p = i;
            x = bad;
            y = good;
        }
        if (!j && (bad >= k) != (good >= k))
            j = i;
    }

    int l = a[p - 1] - d, r = a[p - 1] + d;
    cout << p << ' ' << x << ' ' << y << ' ' << j << '\n';
    cout << l << ' ' << r << '\n';
    lights();
    a[p] = l - 1;
    lights();
    a[p] = l;
    lights();
    return 0;
}
