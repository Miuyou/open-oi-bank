#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int mod = 998244353;
long long power(long long x, int e)
{
    long long ans = 1;
    for (; e; e >>= 1)
    {
        if (e & 1)
            ans = ans * x % mod;
        x = x * x % mod;
    }
    return ans;
}

int sz[N];
long long d = 1, ans[N];
void dfs(int x, int p)
{
    sz[x] = 1;
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            sz[x] += sz[y];
        }
    d = d * sz[x] % mod;
}
void work(int x, int p)
{
    for (int y : v[x])
        if (y != p)
        {
            ans[y] = ans[x] * sz[y] % mod * power(n - sz[y], mod - 2) % mod;
            work(y, x);
        }
}

int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    long long f = 1;
    for (int i = 1; i <= n; ++i)
        f = f * i % mod;
    dfs(1, 0);
    ans[1] = f * power(d, mod - 2) % mod;
    work(1, 0);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
