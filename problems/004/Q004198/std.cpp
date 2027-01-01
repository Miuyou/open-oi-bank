#include <bits/stdc++.h>
using namespace std;
int p[11][10];
set<string> pos, col;
queue<string> q;
int main()
{
    int n, m;
    string s, t;
    cin >> n >> m >> s;
    for (int i = 0; i < n; ++i)
        t += char('0' + i);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
        {
            cin >> p[i][j];
            --p[i][j];
        }
    pos.insert(t);
    q.push(t);
    while (!q.empty())
    {
        string v = q.front();
        q.pop();
        string c;
        for (char x : v)
            c += s[x - '0'];
        col.insert(c);
        for (int i = 0; i < m; ++i)
        {
            string u;
            for (int j = 0; j < n; ++j)
                u += v[p[i][j]];
            if (pos.insert(u).second)
                q.push(u);
        }
    }
    cout << col.size() << " " << pos.size() / col.size() << "\n"
         << *col.begin() << "\n";
}
