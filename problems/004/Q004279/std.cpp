#include <bits/stdc++.h>
using namespace std;
using C = complex<long double>;
const long double pi = acosl(-1);
void fft(vector<C> &a, int sign)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        int t = n >> 1;
        while (j & t)
        {
            j ^= t;
            t >>= 1;
        }
        j ^= t;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1)
    {
        int h = len / 2;
        vector<C> w(h);
        for (int j = 0; j < h; ++j)
        {
            long double t = sign * 2 * pi * j / len;
            w[j] = C(cosl(t), sinl(t));
        }
        for (int i = 0; i < n; i += len)
        {
            for (int j = 0; j < h; ++j)
            {
                C u = a[i + j], v = a[i + j + h] * w[j];
                a[i + j] = u + v;
                a[i + j + h] = u - v;
            }
        }
    }
    if (sign == 1)
        for (C &x : a)
            x /= n;
}
vector<long long> mul(const vector<int> &a, const vector<int> &b)
{
    int m = a.size() + b.size() - 1, n = 1;
    while (n < m)
        n <<= 1;
    vector<C> x(n), y(n);
    for (int i = 0; i < (int)a.size(); ++i)
        x[i] = a[i];
    for (int i = 0; i < (int)b.size(); ++i)
        y[i] = b[i];
    fft(x, -1);
    fft(y, -1);
    for (int i = 0; i < n; ++i)
        x[i] *= y[i];
    fft(x, 1);
    vector<long long> c(m);
    for (int i = 0; i < m; ++i)
        c[i] = llroundl(x[i].real());
    return c;
}
void read(vector<int> &l, vector<int> &h)
{
    for (int i = 0; i < (int)l.size(); ++i)
    {
        int x;
        scanf("%d", &x);
        l[i] = x % 1000;
        h[i] = x / 1000;
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(n), c(m), d(m);
    read(a, b);
    read(c, d);
    auto x = mul(a, c), y = mul(b, d);
    for (int i = 0; i < n; ++i)
        a[i] += b[i];
    for (int i = 0; i < m; ++i)
        c[i] += d[i];
    auto z = mul(a, c);
    for (int i = 0; i < n + m - 1; ++i)
    {
        long long ans = x[i] + 1000 * (z[i] - x[i] - y[i]) + 1000000 * y[i];
        printf("%lld%c", ans, i == n + m - 2 ? '\n' : ' ');
    }
}
