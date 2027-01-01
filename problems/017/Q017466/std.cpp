#include <bits/stdc++.h>
using namespace std;
const int N = 55, mod = 998244353;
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
    int h, s;
    long long t;
    cin >> d >> h >> t >> s;
    mat a = {}, c = {}, p = {}, ans = {};
    for (int i = 0; i < d; ++i)
    {
        string x;
        cin >> x;
        for (int j = 0; j < d; ++j)
            a.a[i][j] = x[j] - '0';
        c.a[i][i] = p.a[i][i] = ans.a[i][i] = 1;
    }
    for (int i = 1; i <= h; ++i)
    {
        string x;
        cin >> x;
        mat b = a;
        for (int j = 0; j < d; ++j)
            if (x[j] == '0')
            {
                for (int k = 0; k < d; ++k)
                    b.a[k][j] = 0;
            }
        c = c * b;
        if (i == t % h)
            p = c;
    }
    for (t /= h; t; t >>= 1, c = c * c)
        if (t & 1)
            ans = ans * c;
    ans = ans * p;
    for (int i = 0; i < d; ++i)
        cout << ans.a[s - 1][i] << " ";
}
