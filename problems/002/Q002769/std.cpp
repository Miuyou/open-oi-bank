#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct Edge
{
    int y, id;
};
vector<Edge> v[N];
vector<int> tour;
vector<vector<int>> ans;
int p[N], m, cnt;
bool used[N + M];
char s[N];
void add(int x, int y, int i)
{
    v[x].push_back({y, i});
    v[y].push_back({x, -i});
}
void dfs(int x)
{
    while (p[x] < (int)v[x].size())
    {
        Edge e = v[x][p[x]++];
        int i = abs(e.id);
        if (used[i])
            continue;
        used[i] = true;
        dfs(e.y);
        tour.push_back(e.id);
    }
}
void collect(int x)
{
    tour.clear();
    dfs(x);
    bool start = true;
    for (int i = (int)tour.size() - 1; i >= 0; --i)
    {
        if (abs(tour[i]) > m)
        {
            start = true;
            continue;
        }
        if (start)
            ans.push_back({});
        start = false;
        ans.back().push_back(tour[i]);
        cnt++;
    }
}
int main()
{
    int n;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        add(x, y, i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (v[i].size() % 2 == 0)
            continue;
        if (s[i] == '0')
        {
            cout << -1;
            return 0;
        }
        add(0, i, m + i);
    }
    collect(0);
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '1' && p[i] < (int)v[i].size())
            collect(i);
    }
    if (cnt != m)
    {
        cout << -1;
        return 0;
    }
    printf("%d\n", (int)ans.size());
    for (auto &a : ans)
    {
        printf("%d", (int)a.size());
        for (int i : a)
            printf(" %d", i);
        puts("");
    }
}
