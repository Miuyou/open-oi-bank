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
int main()
{
    int n, v;
    cin >> n >> v;
    vector<int> f(v + 1);
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        ++f[x];
    }
    auto c = mul(f, f);
    for (int i = 0; i <= 2 * v; ++i)
    {
        if (i % 2 == 0)
            c[i] -= f[i / 2];
        printf("%lld%c", c[i] / 2, i == 2 * v ? '\n' : ' ');
    }
}
