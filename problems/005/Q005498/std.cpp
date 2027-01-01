#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int mod = 998244353;
long long cnt;
bool branch;
int dfs(int x, int p)
{
    int s = 1;
    long long b = 0;
    if (v[x].size() >= 3)
        branch = 1;
    for (int y : v[x])
        if (y != p)
        {
            int k = dfs(y, x);
            cnt += b * k;
            b += 1LL * (s - 1) * k;
            s += k;
        }
    cnt += b * (n - s);
    return s;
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
    dfs(1, 0);
    long long z = 1;
    if (!branch)
    {
        for (int i = 2; i < n; ++i)
            z = z * i % mod;
        cout << n - 1 << ' ' << z;
    }
    else
    {
        for (int i = 2; i <= n - 4; ++i)
            z = z * i % mod;
        cout << 2 << ' ' << z * 6 % mod * (cnt % mod) % mod;
    }
}
