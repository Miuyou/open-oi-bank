#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
struct edge
{
    int y;
    char c;
};
vector<edge> v[N];
vector<int> rev[N], a, b;
int d[N], cnt[N];
bool vis[N];
queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        char c;
        scanf("%d%d %c", &x, &y, &c);
        v[x].push_back({y, c});
        rev[y].push_back(x);
    }
    fill(d + 1, d + n + 1, -1);
    d[n] = 0;
    q.push(n);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : rev[x])
        {
            if (d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            q.push(y);
        }
    }
    if (d[1] == -1)
    {
        puts("-1");
        return 0;
    }
    a.push_back(1);
    cnt[1] = 1;
    for (int i = d[1]; i >= 1; --i)
    {
        char c = 'z';
        for (int x : a)
        {
            for (auto e : v[x])
            {
                if (d[e.y] == i - 1)
                    c = min(c, e.c);
            }
        }
        putchar(c);
        b.clear();
        for (int x : a)
        {
            for (auto e : v[x])
            {
                if (d[e.y] != i - 1 || e.c != c)
                    continue;
                int y = e.y;
                cnt[y] = (cnt[y] + cnt[x]) % mod;
                if (!vis[y])
                {
                    b.push_back(y);
                    vis[y] = true;
                }
            }
        }
        a.swap(b);
    }
    printf("\n%d\n", cnt[n]);
}
