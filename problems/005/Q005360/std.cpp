#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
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

int w[N], best, cnt, sec, num;
bool vis[N];
void dfs(int x)
{
    vis[x] = 1;
    if (w[x] < best)
    {
        sec = best;
        num = cnt;
        best = w[x];
        cnt = 0;
    }
    if (w[x] == best)
        cnt++;
    else if (w[x] < sec)
    {
        sec = w[x];
        num = 1;
    }
    else if (w[x] == sec)
        num++;
    for (int y : v[x])
        if (!vis[y])
            dfs(y);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    read();
    long long ans = 0, ways = 1;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            best = sec = INT_MAX;
            cnt = num = 0;
            dfs(i);
            if (cnt > 1)
            {
                ans += 2LL * best;
                ways = ways * (1LL * cnt * (cnt - 1) / 2 % 998244353) % 998244353;
            }
            else if (num)
            {
                ans += best + sec;
                ways = ways * num % 998244353;
            }
            else
            {
                puts("-1");
                return 0;
            }
        }
    cout << ans << " " << ways;
}
