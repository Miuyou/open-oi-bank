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

int k, ans;
bool vis[N];
void dfs(int x)
{
    vis[x] = 1;
    if (++ans == k)
        return;
    for (int y : v[x])
        if (!vis[y])
        {
            dfs(y);
            if (ans == k)
                return;
        }
    vis[x] = 0;
}
int main()
{
    cin >> n >> m >> k;
    read();
    dfs(1);
    cout << ans;
}
