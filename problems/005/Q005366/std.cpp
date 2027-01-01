#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int p[N], r[N];
vector<int> v[N];
bool vis[N];
queue<int> q;
bool cmp(int x, int y)
{
    return r[x] < r[y];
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
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        r[p[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
        sort(v[i].begin(), v[i].end(), cmp);
    q.push(1);
    vis[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = q.front();
        q.pop();
        if (x != p[i])
        {
            puts("NO");
            return 0;
        }
        for (int y : v[x])
            if (!vis[y])
            {
                vis[y] = 1;
                q.push(y);
            }
    }
    puts("YES");
}
