#include <bits/stdc++.h>
using namespace std;
int id[1005];
int main()
{
    int m, n, k = 0;
    cin >> m >> n;
    for (int i = 1; i <= n; ++i)
        cin >> id[i];
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        if (c > 0 && (!k || id[i] < id[k]))
            k = i;
    }
    int h = 0;
    long long p = 0, q = 1;
    for (int i = 1; i <= m; ++i)
    {
        int v, b, t = 0;
        cin >> v >> b;
        for (int j = 1; j <= n; ++j)
        {
            int a;
            cin >> a;
            if (j == k)
                t = a;
        }
        if (t <= 0)
            continue;
        if (!h || b * q < p * t || (b * q == p * t && v < h))
            h = v, p = b, q = t;
    }
    if (!k)
        cout << "OPT";
    else if (!h)
        cout << "INF " << id[k];
    else
        cout << id[k] << " " << h << " " << p / gcd(p, q) << " " << q / gcd(p, q);
}
