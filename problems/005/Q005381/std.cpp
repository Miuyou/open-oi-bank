#include <bits/stdc++.h>
using namespace std;
int n, m, k;
vector<int> v[9];
unordered_map<string, int> d;
queue<string> q;
string read()
{
    string s;
    for (int i = 0; i < n; ++i)
    {
        int x;
        cin >> x;
        s += char('0' + x);
    }
    return s;
}
int main()
{
    cin >> n >> m >> k;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        x--;
        y--;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    string s;
    for (int i = 0; i < n; ++i)
        s += char('0' + i);
    d[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        s = q.front();
        q.pop();
        int x = s.find('0'), t = d[s];
        for (int y : v[x])
        {
            swap(s[x], s[y]);
            if (!d.count(s))
            {
                d[s] = t + 1;
                q.push(s);
            }
            swap(s[x], s[y]);
        }
    }
    while (k--)
    {
        s = read();
        if (d.count(s))
            cout << d[s] << "\n";
        else
            puts("-1");
    }
}
