#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
vector<int> v[N];
bool vis[N], loop;
int cnt, sum;
void dfs(int x)
{
    vis[x] = true;
    ++cnt;
    sum += v[x].size();
    for (int y : v[x])
    {
        if (x == y)
            loop = true;
        if (!vis[y])
            dfs(y);
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    long long ans = 1;
    for (int i = 1; i <= m; ++i)
    {
        if (vis[i])
            continue;
        cnt = sum = 0;
        loop = false;
        dfs(i);
        int e = sum / 2;
        if (e > cnt)
            ans = 0;
        else if (e < cnt)
            ans = ans * cnt % mod;
        else if (!loop)
            ans = ans * 2 % mod;
    }
    cout << ans;
}
