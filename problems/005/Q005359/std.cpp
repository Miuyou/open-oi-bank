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

int cnt[3], a, b;
bool vis[N];
void dfs(int x)
{
    vis[x] = 1;
    a++;
    b += v[x].size();
    for (int y : v[x])
        if (!vis[y])
            dfs(y);
}
int main()
{
    cin >> n >> m;
    read();
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            a = b = 0;
            dfs(i);
            cnt[min(2, b / 2 - a + 1)]++;
        }
    cout << cnt[0] << " " << cnt[1] << " " << cnt[2];
}
