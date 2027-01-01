#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int d[N][2], in[N];
struct node
{
    int x, k;
};
queue<node> q;
queue<int> b;
int main()
{
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    memset(d, -1, sizeof(d));
    d[1][0] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, k] = q.front();
        q.pop();
        if (v[x].empty() && k)
        {
            cout << d[x][k];
            return 0;
        }
        for (int y : v[x])
            if (d[y][k ^ 1] < 0)
            {
                d[y][k ^ 1] = d[x][k] + 1;
                q.push({y, k ^ 1});
            }
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i][0] >= 0 || d[i][1] >= 0)
        {
            ++cnt;
            for (int y : v[i])
                in[y]++;
        }
    for (int i = 1; i <= n; ++i)
        if (!in[i] && (d[i][0] >= 0 || d[i][1] >= 0))
            b.push(i);
    while (!b.empty())
    {
        int x = b.front();
        b.pop();
        --cnt;
        for (int y : v[x])
            if (!--in[y])
                b.push(y);
    }
    puts(cnt ? "LOOP" : "EVEN");
}
