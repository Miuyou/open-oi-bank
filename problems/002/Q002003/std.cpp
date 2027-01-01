#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int pos[N], a[200010], f[30];
bool used[N];
int split(int x)
{
    int k = 0;
    while (x > 1)
    {
        int d = lp[x];
        f[++k] = d;
        while (x % d == 0)
            x /= d;
    }
    return k;
}
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    int r = n + 1;
    for (int i = n; i; --i)
    {
        int k = split(a[i]);
        bool ok = true;
        for (int j = 1; j <= k; ++j)
            if (pos[f[j]])
                ok = false;
        if (!ok)
            break;
        for (int j = 1; j <= k; ++j)
            pos[f[j]] = i;
        r = i;
    }
    int len = r - 1, l = 1;
    for (int i = 1; i <= n; ++i)
    {
        int k = split(a[i]);
        bool ok = true;
        r = max(r, i + 1);
        for (int j = 1; j <= k; ++j)
        {
            int d = f[j];
            if (used[d])
                ok = false;
            used[d] = true;
            r = max(r, pos[d] + 1);
        }
        if (!ok)
            break;
        if (r - i - 1 < len)
        {
            len = r - i - 1;
            l = i + 1;
        }
    }
    cout << len << ' ' << (len ? l : 0);
}
