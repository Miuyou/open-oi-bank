#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int n, a[N], u[N], v[N], l = 1, r, p = 1, t, x = 1;
void add(int i, int k)
{
    while (l <= r && a[u[r]] <= a[i])
        --r;
    while (p <= t && a[v[t]] >= a[i])
        --t;
    u[++r] = v[++t] = i;
    while (a[u[l]] - a[v[p]] > k)
    {
        if (u[l] == x)
            ++l;
        if (v[p] == x)
            ++p;
        ++x;
    }
}

const long long inf = 1LL << 60;
long long f[N], g[N];
int c[N], q[N];
int main()
{
    int k, d;
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    int h = 1, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        add(i, k);
        int j = i - d + 1;
        if (j > 0 && f[j - 1] != inf)
        {
            g[j] = f[j - 1] + c[j];
            while (h <= b && g[q[b]] >= g[j])
                --b;
            q[++b] = j;
        }
        while (h <= b && q[h] < x)
            ++h;
        f[i] = h <= b ? g[q[h]] : inf;
    }
    cout << (f[n] == inf ? -1 : f[n]);
}
