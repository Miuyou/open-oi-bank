#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1000010;
int p[N], l[N], r[N], a[N];
bool used[N], ok[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int h = m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        h = max(h, a[i]);
    }
    vector<int> primes;
    for (int i = 2; i <= h; ++i)
    {
        if (!p[i])
        {
            p[i] = i;
            primes.push_back(i);
        }
        for (int d : primes)
        {
            if (d > h / i)
                break;
            p[i * d] = d;
            if (d == p[i])
                break;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            used[p[x]] = true;
            x /= p[x];
        }
    }
    ok[1] = true;
    for (int i = 2; i <= m; ++i)
    {
        ok[i] = !used[p[i]] && ok[i / p[i]];
        l[i] = ok[i] ? i : l[i - 1];
    }
    for (int i = m; i >= 2; --i)
        r[i] = ok[i] ? i : r[i + 1];
    while (q--)
    {
        int x, y = 0;
        ll d, u, best = 1LL << 60;
        cin >> x >> d >> u;
        if (l[x])
            best = (x - l[x]) * d, y = l[x];
        if (r[x] && (r[x] - x) * u < best)
            best = (r[x] - x) * u, y = r[x];
        if (!y)
            cout << "-1\n";
        else
            cout << best << " " << y << "\n";
    }
}
