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
int main()
{
    int n, m = 1;
    cin >> n;
    while (m < 2 * n - 1)
        m <<= 1;
    vector<C> a(m);
    for (int i = 0, x; i < n; ++i)
    {
        scanf("%d", &x);
        a[i].real(x);
    }
    for (int i = 0, x; i < n; ++i)
    {
        scanf("%d", &x);
        a[i].imag(x);
    }
    fft(a, -1);
    for (C &x : a)
        x *= x;
    fft(a, 1);
    for (int i = 0; i < 2 * n - 1; ++i)
        printf("%lld%c", llroundl(a[i].real()), i == 2 * n - 2 ? '\n' : ' ');
    for (int i = 0; i < 2 * n - 1; ++i)
        printf("%lld%c", llroundl(a[i].imag() / 2), i == 2 * n - 2 ? '\n' : ' ');
}
