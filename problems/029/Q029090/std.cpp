#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 20;
int c[N], s[N];
ll f[N][N], g[N][N];
void print(ll a, ll b)
{
    ll d = gcd(a, b);
    cout << a / d << " " << b / d;
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int m, k;
        cin >> m >> k;
        for (int i = 1; i <= m; ++i)
        {
            cin >> c[i];
            s[i] = s[i - 1] + c[i];
        }
        int n = s[m], good = 0;
        ll fac = 1;
        for (int i = 2; i <= n; ++i)
            fac *= i;
        for (int i = 1; i <= m; ++i)
        {
            int b = 0;
            if (k <= s[i - 1])
                b = s[i - 1];
            else if (k > s[i])
                b = n - s[i];
            if (4 * b <= 3 * n)
                good += c[i];
        }
        for (int len = 1; len <= m; ++len)
        {
            for (int l = 1; l + len - 1 <= m; ++l)
            {
                int r = l + len - 1;
                int z = s[r] - s[l - 1];
                bool active = s[l - 1] < k && k <= s[r];
                ll a = 0, b = 0;
                for (int i = l; i <= r; ++i)
                {
                    a += c[i] * (f[l][i - 1] + f[i + 1][r]);
                    if (!active)
                        continue;
                    if (k <= s[i - 1])
                        b += c[i] * g[l][i - 1];
                    else if (k > s[i])
                        b += c[i] * g[i + 1][r];
                }
                f[l][r] = (z - 1) * fac + a / z;
                if (active)
                    g[l][r] = (z - 1) * fac + b / z;
            }
        }
        print(f[1][m], fac);
        cout << " ";
        print(g[1][m], fac);
        cout << " ";
        print(good, n);
        cout << "\n";
    }
}
