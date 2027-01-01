#include <bits/stdc++.h>
using namespace std;
int l[10], r[10], m;
unordered_map<string, int> d[2];
void bfs(string s, int h, int k)
{
    queue<string> q;
    d[k][s] = 0;
    q.push(s);
    while (!q.empty())
    {
        string t = q.front();
        q.pop();
        int x = d[k][t];
        if (x == h)
            continue;
        for (int i = 1; i <= m; ++i)
        {
            string u = t;
            int p = k ? r[i] - 1 : l[i] + 1;
            rotate(u.begin() + l[i], u.begin() + p, u.begin() + r[i]);
            if (d[k].count(u))
                continue;
            d[k][u] = x + 1;
            q.push(u);
        }
    }
}
int main()
{
    int n, k;
    string s, t;
    cin >> n >> m >> k >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        cin >> l[i] >> r[i];
        l[i]--;
    }
    bfs(s, k / 2, 0);
    bfs(t, k - k / 2, 1);
    int ans = k + 1;
    for (auto &[a, x] : d[0])
    {
        auto it = d[1].find(a);
        if (it != d[1].end())
            ans = min(ans, x + it->second);
    }
    cout << (ans > k ? -1 : ans);
}
