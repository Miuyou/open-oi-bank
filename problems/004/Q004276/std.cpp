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
    int n, m, h, w;
    cin >> n >> m >> h >> w;
    int len = (h - 1) * m + w;
    vector<int> a(n * m), b(len);
    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            a[i * m + j] = s[j] - '0';
    }
    for (int i = 0; i < h; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < w; ++j)
            b[len - 1 - i * m - j] = s[j] - '0';
    }
    auto c = mul(a, b);
    long long best = -1;
    int x = 0, y = 0;
    for (int i = 0; i + h <= n; ++i)
        for (int j = 0; j + w <= m; ++j)
        {
            long long v = c[len - 1 + i * m + j];
            if (v > best)
            {
                best = v;
                x = i + 1;
                y = j + 1;
            }
        }
    cout << best << " " << x << " " << y;
}
