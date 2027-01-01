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
    int n;
    cin >> n;
    vector<int> a(n), b(n * 2);
    long long s = 0;
    for (int i = 0; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        s += x * x;
        a[n - 1 - i] = x;
    }
    for (int i = 0; i < n; ++i)
    {
        scanf("%d", &b[i]);
        s += b[i] * b[i];
        b[i + n] = b[i];
    }
    auto c = mul(a, b);
    int pos = 0;
    for (int i = 1; i < n; ++i)
        if (c[n - 1 + i] > c[n - 1 + pos])
            pos = i;
    cout << s - 2 * c[n - 1 + pos] << " " << pos;
}
