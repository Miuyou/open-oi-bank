#include <bits/stdc++.h>
using namespace std;

void limit(int &l, int &r)
{
    int d, u, b;
    cin >> d >> u >> b;
    if (d <= 0)
    {
        if (!b)
            r = 0;
        return;
    }
    int k = 0;
    while (k < 20 && u < (1 << (19 - k)))
        ++k;
    if (k == 0)
    {
        if (b)
            r = 0;
        return;
    }
    int t = (d - 1) / k + 1;
    if (b)
        l = max(l, t);
    else
        r = min(r, t - 1);
}

int main()
{
    int n, m;
    cin >> n >> m;
    int l = 1, r = m;
    while (n--)
        limit(l, r);
    cout << max(0, r - l + 1);
}
