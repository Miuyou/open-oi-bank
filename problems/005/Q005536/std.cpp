#include <bits/stdc++.h>
using namespace std;
const int N = 25;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int c[N];
bool dfs(int x, int k)
{
    c[x] = k;
    for (int y : v[x])
    {
        if (c[y] == k)
            return 0;
        if (!c[y] && !dfs(y, 3 - k))
            return 0;
    }
    return 1;
}
long long calc(int z)
{
    for (int i = 1; i <= n; ++i)
        c[i] = (z >> (i - 1) & 1) ? 3 : 0;
    for (int i = 1; i <= n; ++i)
        if (c[i] == 3)
            for (int y : v[i])
                if (c[y] == 3)
                    return 0;
    long long t = 1;
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            if (!dfs(i, 1))
                return 0;
            t *= 2;
        }
    return t;
}
int main()
{
    cin >> n >> m;
    read();
    long long ans = 0;
    for (int i = 0; i < (1 << n); ++i)
        ans += calc(i);
    cout << ans;
}
