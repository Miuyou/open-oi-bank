#include <bits/stdc++.h>
using namespace std;
const int N = 60, mod = 998244353;
int d;
struct mat
{
    int a[N][N];
    mat operator*(const mat &b) const
    {
        mat c = {};
        for (int i = 0; i < d; ++i)
        {
            for (int k = 0; k < d; ++k)
            {
                if (!a[i][k])
                    continue;
                for (int j = 0; j < d; ++j)
                    c.a[i][j] = (c.a[i][j] + 1LL * a[i][k] * b.a[k][j]) % mod;
            }
        }
        return c;
    }
};
int main()
{
    int m, c, s, u;
    cin >> d >> m >> c >> s >> u;
    mat b = {}, f = {};
    for (int i = 0; i < d; ++i)
    {
        string a;
        cin >> a;
        for (int j = 0; j < d; ++j)
            b.a[i][j] = a[j] - '0';
        f.a[i][i] = 1;
    }
    for (int k = 0; k < m; ++k)
    {
        mat g = {};
        for (int i = 0; i < d; ++i)
            for (int j = 0; j < d; ++j)
                g.a[i][j] = (1LL * c * b.a[i][j] + (i == j)) % mod;
        f = f * g;
        b = b * b;
    }
    cout << f.a[s - 1][u - 1];
}
