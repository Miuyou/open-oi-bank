#include <bits/stdc++.h>
using namespace std;
const string goal = "123456780";
struct node
{
    int f, g;
    string s;
    bool operator<(const node &b) const
    {
        return f > b.f;
    }
};
priority_queue<node> q;
unordered_map<string, int> d;
int h(const string &s)
{
    int ans = 0;
    for (int i = 0; i < 9; ++i)
    {
        int x = s[i] - '0';
        if (x)
            ans += x * (abs(i / 3 - (x - 1) / 3) + abs(i % 3 - (x - 1) % 3));
    }
    return ans;
}
int main()
{
    string s, t;
    for (int i = 0; i < 3; ++i)
    {
        cin >> t;
        s += t;
    }
    d[s] = 0;
    q.push({h(s), 0, s});
    while (!q.empty())
    {
        auto [f, g, u] = q.top();
        q.pop();
        if (g != d[u])
            continue;
        if (u == goal)
        {
            cout << g;
            return 0;
        }
        int p = u.find('0');
        for (int i = 0; i < 9; ++i)
        {
            if (abs(p / 3 - i / 3) + abs(p % 3 - i % 3) != 1)
                continue;
            int w = g + u[i] - '0';
            string v = u;
            swap(v[p], v[i]);
            if (d.count(v) && d[v] <= w)
                continue;
            d[v] = w;
            q.push({w + h(v), w, v});
        }
    }
    cout << -1;
}
