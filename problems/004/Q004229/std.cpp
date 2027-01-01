#include <bits/stdc++.h>
using namespace std;
int mod;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
const int N = 305;
long long a[N][N * 2];
int pos[N];
int reduce_rows(int n, int m, int w)
{
    int r = 0;
    for (int j = 1; j <= m; ++j)
    {
        int p = r + 1;
        while (p <= n && !a[p][j])
            ++p;
        if (p > n)
            continue;
        ++r;
        pos[r] = j;
        swap(a[r], a[p]);
        long long t = power(a[r][j], mod - 2);
        for (int h = j; h <= w; ++h)
            a[r][h] = a[r][h] * t % mod;
        for (int i = 1; i <= n; ++i)
        {
            if (i == r || !a[i][j])
                continue;
            long long k = a[i][j];
            for (int h = j; h <= w; ++h)
                a[i][h] = (a[i][h] - k * a[r][h] % mod + mod) % mod;
        }
    }
    return r;
}
long long x[N];
bool pivot[N];
int main()
{
    int n, m;
    cin >> n >> m >> mod;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    int r = reduce_rows(n, m, m);
    cout << m - r << "\n";
    for (int i = 1; i <= r; ++i)
        pivot[pos[i]] = true;
    for (int j = 1; j <= m; ++j)
    {
        if (pivot[j])
            continue;
        x[j] = 1;
        for (int i = 1; i <= r; ++i)
            x[pos[i]] = (mod - a[i][j]) % mod;
        for (int i = 1; i <= m; ++i)
            cout << x[i] << (i == m ? '\n' : ' ');
        x[j] = 0;
    }
}
