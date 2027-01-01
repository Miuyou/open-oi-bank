#include <bits/stdc++.h>
using namespace std;
const int N = 100005, M = 262144, P = 998244353;
int n, w[N], c[N], f[N], x[M], y[M];
int power(int a, int b)
{
    int s = 1;
    for (; b; b >>= 1, a = 1LL * a * a % P)
    {
        if (b & 1)
            s = 1LL * s * a % P;
    }
    return s;
}
void ntt(int *a, int n, int op)
{
    for (int i = 1, j = 0; i < n; ++i)
    {
        int k = n >> 1;
        for (; j & k; k >>= 1)
            j ^= k;
        j ^= k;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int h = 2; h <= n; h <<= 1)
    {
        int g = power(3, (P - 1) / h);
        if (op == -1)
            g = power(g, P - 2);
        for (int i = 0; i < n; i += h)
        {
            int w = 1;
            for (int j = 0; j < h / 2; ++j)
            {
                int u = a[i + j], v = 1LL * a[i + j + h / 2] * w % P;
                a[i + j] = u + v;
                if (a[i + j] >= P)
                    a[i + j] -= P;
                a[i + j + h / 2] = u - v;
                if (a[i + j + h / 2] < 0)
                    a[i + j + h / 2] += P;
                w = 1LL * w * g % P;
            }
        }
    }
    if (op == -1)
    {
        int v = power(n, P - 2);
        for (int i = 0; i < n; ++i)
            a[i] = 1LL * a[i] * v % P;
    }
}
void solve(int l, int r)
{
    if (l == r)
    {
        if (l == 0)
            f[l] = 1;
        else
            f[l] = 1LL * f[l] * c[l] % P;
        return;
    }
    int mid = (l + r) / 2;
    solve(l, mid);
    if (r - l <= 64)
    {
        for (int i = l; i <= mid; ++i)
        {
            for (int j = mid + 1; j <= r; ++j)
                f[j] = (f[j] + 1LL * f[i] * w[j - i]) % P;
        }
    }
    else
    {
        int t = 1;
        while (t < mid - l + r - l + 1)
            t <<= 1;
        fill(x, x + t, 0);
        fill(y, y + t, 0);
        for (int i = l; i <= mid; ++i)
            x[i - l] = f[i];
        for (int i = 1; i <= r - l; ++i)
            y[i] = w[i];
        ntt(x, t, 1);
        ntt(y, t, 1);
        for (int i = 0; i < t; ++i)
            x[i] = 1LL * x[i] * y[i] % P;
        ntt(x, t, -1);
        for (int i = mid + 1; i <= r; ++i)
        {
            f[i] += x[i - l];
            if (f[i] >= P)
                f[i] -= P;
        }
    }
    solve(mid + 1, r);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        w[i] %= P;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        c[i] %= P;
    }
    solve(0, n);
    cout << f[n] << '\n';
}
