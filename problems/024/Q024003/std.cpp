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

int l[200010], r[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        l[i] = 1, r[i] = m;
        limit(l[i], r[i]);
    }
    for (int i = n; i >= 1; --i)
    {
        l[i] = max(l[i], l[i + 1]);
        if (l[i] > r[i])
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << l[i] << " ";
}
