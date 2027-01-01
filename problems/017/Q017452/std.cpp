#include <bits/stdc++.h>
using namespace std;
const int N = 65, mod = 998244353;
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
    long long n;
    int k, b;
    cin >> n >> k >> b;
    d = k * (b + 1);
    mat a = {}, ans = {};
    for (int i = 0; i < d; ++i)
    {
        int v = i % k;
        a.a[i][i] = v;
        if (i + 1 < d)
            a.a[i][i + 1] = k - v;
        ans.a[i][i] = 1;
    }
    for (; n; n >>= 1, a = a * a)
        if (n & 1)
            ans = ans * a;
    int sum = 0;
    for (int i = b * k; i < d; ++i)
        sum = (sum + ans.a[0][i]) % mod;
    cout << sum;
}
