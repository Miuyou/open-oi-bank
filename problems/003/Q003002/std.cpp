#include <bits/stdc++.h>
using namespace std;
int d[520], sgn[520], tot = 1;
long long countUp(int x)
{
    long long ans = 0;
    for (int i = 1; i <= tot; ++i)
        ans += sgn[i] * (x / d[i]);
    return ans;
}
void add(int p)
{
    for (int i = 1; i <= tot; ++i)
    {
        d[tot + i] = d[i] * p;
        sgn[tot + i] = -sgn[i];
    }
    tot *= 2;
}
int main()
{
    int n, q;
    cin >> n >> q;
    d[1] = sgn[1] = 1;
    int v = n;
    for (int p = 2; p <= v / p; ++p)
    {
        if (v % p)
            continue;
        add(p);
        while (v % p == 0)
            v /= p;
    }
    if (v > 1)
        add(v);
    long long step = countUp(n);
    while (q--)
    {
        long long k;
        cin >> k;
        long long base = (k - 1) / step * n;
        k = (k - 1) % step + 1;
        int l = 1, r = n;
        while (l < r)
        {
            int mid = (l + r) / 2;
            if (countUp(mid) >= k)
                r = mid;
            else
                l = mid + 1;
        }
        cout << base + l << '\n';
    }
}
