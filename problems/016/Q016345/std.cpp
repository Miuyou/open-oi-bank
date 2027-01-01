#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
vector<pair<int, int>> e[N];
int a[N];
int main()
{
    int n, m, k, s;
    cin >> n >> m >> k >> s;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, d;
        cin >> u >> v >> d;
        e[u].push_back({v, d});
        e[v].push_back({u, (k - d) % k});
    }
    fill(a + 1, a + n + 1, -1);
    int g = k, c = 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != -1)
            continue;
        ++c;
        queue<int> q;
        q.push(i);
        a[i] = 0;
        int h = 0;
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            ++h;
            sum += a[u];
            for (auto [v, d] : e[u])
            {
                int x = (a[u] + d) % k;
                if (a[v] == -1)
                {
                    a[v] = x;
                    q.push(v);
                }
                else if (a[v] != x)
                {
                    cout << 0;
                    return 0;
                }
            }
        }
        g = gcd(g, h);
    }
    if ((s - sum) % g)
        cout << 0;
    else
        cout << g * power(k, c - 1) % mod;
}
