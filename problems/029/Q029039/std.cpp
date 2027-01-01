#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 16;
ll c[N][N], f[N], g[N];
void print(ll a, ll b)
{
    ll d = gcd(a, b);
    cout << a / d << '/' << b / d;
}
int main()
{
    for (int i = 0; i < N; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
    }
    int T;
    cin >> T;
    while (T--)
    {
        int n, h, k;
        cin >> n >> h >> k;
        ll p = 1, q = c[n][k];
        f[0] = g[0] = 1;
        for (int i = 1; i <= k; ++i)
        {
            f[i] = f[i - 1] * h;
            g[i] = g[i - 1] * (n - h);
            p *= n;
        }
        ll best = -1;
        int id = 0;
        for (int i = 0; i <= k; ++i)
        {
            ll a = f[i] * g[k - i] * c[k][i];
            ll b = c[h][i] * c[n - h][k - i];
            print(a, p);
            cout << ' ';
            print(b, q);
            cout << '\n';
            ll d = abs(a * q - b * p);
            if (d > best)
            {
                best = d;
                id = i;
            }
        }
        cout << id << '\n';
    }
}
