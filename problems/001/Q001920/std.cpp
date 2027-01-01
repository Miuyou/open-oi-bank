#include <bits/stdc++.h>
using namespace std;
struct Group
{
    long long d;
    int len;
} a[70], b[70];
int main()
{
    int n, tot = 0, best = 0, cnt = 0;
    long long t;
    cin >> n >> t;
    while (n--)
    {
        int p;
        scanf("%d", &p);
        if (p > t)
        {
            tot = 0;
            continue;
        }
        int k = 1;
        b[k] = {p, 1};
        for (int i = 1; i <= tot; ++i)
        {
            long long x = a[i].d / gcd(a[i].d, p);
            if (x > t / p)
                break;
            x *= p;
            if (x == b[k].d)
                b[k].len = a[i].len + 1;
            else
                b[++k] = {x, a[i].len + 1};
        }
        tot = k;
        for (int i = 1; i <= tot; ++i)
            a[i] = b[i];
        if (a[k].len > best)
        {
            best = a[k].len;
            cnt = 1;
        }
        else if (a[k].len == best)
            ++cnt;
    }
    cout << best << ' ' << cnt;
}
