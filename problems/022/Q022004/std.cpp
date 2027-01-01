#include <bits/stdc++.h>
using namespace std;
const int N = 605 * 605;
struct Node
{
    int x, id, d;
};
bool open_cell[N], many[N];
int a[N], rep[N], w[N], fa[N], sz[N];
vector<int> group[N];
queue<Node> q;
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
void merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
void init(int x)
{
    fa[x] = x;
    sz[x] = w[x];
}
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    int len = m + 2, lim = (n + 1) * len;
    int step[] = {-1, 1, -len, len};
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
        {
            int x = i * len + j;
            open_cell[x] = s[j - 1] != '#';
            if (s[j - 1] == '*')
            {
                a[x] = x;
                q.push({x, x, 0});
            }
        }
    }
    while (!q.empty())
    {
        auto [x, id, t] = q.front();
        q.pop();
        if (t == d)
            continue;
        for (int h : step)
        {
            int y = x + h;
            if (!open_cell[y] || many[y] || a[y] == id)
                continue;
            if (a[y])
                many[y] = 1;
            else
                a[y] = id;
            q.push({y, id, t + 1});
        }
    }
    int ans = 0;
    queue<int> que;
    for (int i = len; i < lim; ++i)
        if (open_cell[i] && !many[i])
        {
            if (a[i])
            {
                group[a[i]].push_back(i);
                rep[i] = i;
                w[i] = 1;
            }
            else if (!rep[i])
            {
                rep[i] = i;
                que.push(i);
                while (!que.empty())
                {
                    int x = que.front();
                    que.pop();
                    ++w[i];
                    for (int h : step)
                    {
                        int y = x + h;
                        if (open_cell[y] && !a[y] && !rep[y])
                        {
                            rep[y] = i;
                            que.push(y);
                        }
                    }
                }
                ans = max(ans, w[i]);
            }
        }
    for (int p = len; p < lim; ++p)
    {
        for (int x : group[p])
        {
            init(x);
            for (int h : step)
            {
                int y = x + h;
                if (rep[y] && !a[y])
                    init(rep[y]);
            }
        }
        for (int x : group[p])
        {
            for (int h : step)
            {
                int y = x + h;
                if (rep[y] && (!a[y] || a[y] == p))
                    merge(x, rep[y]);
            }
            ans = max(ans, sz[find(x)]);
        }
    }
    cout << ans;
}
