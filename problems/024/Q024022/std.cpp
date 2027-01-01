#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N], k[N];
int c[N];
map<long long, long long> f;
void add(long long l, long long r, long long v)
{
    f[l] += v;
    f[r + 1] -= v;
}
int main()
{
    int n, b, q;
    long long len;
    cin >> n >> b >> len >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        c[i] = b ^ ((i - 1) & 1);
    }
    int l = 1, r = 1;
    long long x = a[1], y = a[1], s = 0;
    while (len)
    {
        long long h = min(y, len);
        s += h * c[r];
        len -= h;
        y -= h;
        if (!y)
            y = a[++r];
    }
    add(s, s, 1);
    while (r <= n)
    {
        long long h = min(x, y), d = c[r] - c[l], t = s + h * d;
        if (!d)
            add(s, s, h);
        else
            add(min(s + d, t), max(s + d, t), 1);
        s = t;
        x -= h;
        y -= h;
        if (!x)
            x = a[++l];
        if (!y)
            y = a[++r];
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> k[i];
        f[k[i]] += 0;
    }
    long long sum = 0;
    for (auto &[p, v] : f)
    {
        sum += v;
        v = sum;
    }
    for (int i = 1; i <= q; ++i)
        cout << f[k[i]] << " ";
}
