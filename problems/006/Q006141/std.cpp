#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int n, a[N], b[N];
bool vis[N];
vector<int> p;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 2; i <= n; ++i)
        if (!vis[i])
        {
            p.push_back(i);
            for (int j = n / i; j; --j)
            {
                vis[i * j] = 1;
                a[j] = (a[j] + a[i * j]) % mod;
                b[j] = (b[j] + b[i * j]) % mod;
            }
        }
    for (int i = 1; i <= n; ++i)
        a[i] = 1LL * a[i] * b[i] % mod;
    for (int x : p)
        for (int i = 1; i <= n / x; ++i)
            a[i] = (a[i] - a[x * i] + mod) % mod;
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
