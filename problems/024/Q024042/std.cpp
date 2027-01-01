#include <bits/stdc++.h>
using namespace std;

struct Info
{
    int d;
    long long cnt;
};
int p[3];
map<string, Info> f[2];

void bfs(string s, int b, int h)
{
    queue<string> q;
    q.push(s);
    f[b][s] = {0, 1};
    while (!q.empty())
    {
        string x = q.front();
        q.pop();
        auto [d, cnt] = f[b][x];
        if (d == h)
            continue;
        for (int i = 0; i < 3; ++i)
        {
            string y = x;
            if (b == 0)
            {
                y.erase(p[i], 1);
                y.push_back('A' + i);
            }
            else
            {
                int j = y.back() - 'A';
                y.pop_back();
                y.insert(p[j], 1, 'A' + i);
            }
            auto it = f[b].find(y);
            if (it == f[b].end())
            {
                f[b][y] = {d + 1, cnt};
                q.push(y);
            }
            else if (it->second.d == d + 1)
            {
                it->second.cnt += cnt;
            }
        }
    }
}

int main()
{
    int n, k;
    string s, t;
    cin >> n >> k;
    for (int i = 0; i < 3; ++i)
    {
        cin >> p[i];
        p[i]--;
    }
    cin >> s >> t;
    bfs(s, 0, k / 2);
    bfs(t, 1, (k + 1) / 2);
    int d = k + 1;
    for (auto &[x, a] : f[0])
    {
        auto it = f[1].find(x);
        if (it != f[1].end())
            d = min(d, a.d + it->second.d);
    }
    long long ans = 0;
    if (d <= k)
    {
        for (auto &[x, a] : f[0])
        {
            if (a.d != d / 2)
                continue;
            auto it = f[1].find(x);
            if (it != f[1].end() && a.d + it->second.d == d)
            {
                ans += a.cnt * it->second.cnt;
            }
        }
    }
    cout << ans;
}
