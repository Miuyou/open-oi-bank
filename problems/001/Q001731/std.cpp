#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, h, p[N], d[N];
bool check()
{
    int x = h;
    for (int i = 1; i <= n; ++i)
    {
        if (!x)
            return false;
        x = p[x];
    }
    return !x;
}
int main()
{
    cin >> n >> h;
    for (int i = 0; i <= n; ++i)
        if (i != h)
            d[i] = -1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        d[p[i]]++;
    }
    if (check())
    {
        cout << "0 0";
        return 0;
    }
    int a = -1, b = -1;
    for (int i = 0; i <= n; ++i)
    {
        if (!d[i])
            continue;
        if (d[i] == 1 && a < 0)
            a = i;
        else if (d[i] == -1 && b < 0)
            b = i;
        else
        {
            cout << -1;
            return 0;
        }
    }
    if (a >= 0 && b >= 0)
    {
        for (int i = 1; i <= n; ++i)
            if (p[i] == a)
            {
                p[i] = b;
                if (check())
                {
                    cout << i << " " << b;
                    return 0;
                }
                p[i] = a;
            }
    }
    cout << -1;
}
