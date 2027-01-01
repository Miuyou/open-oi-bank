#include <bits/stdc++.h>
using namespace std;
const int N = 610;
string a[N];
vector<int> v[N];
int d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        string b;
        cin >> b;
        for (int j = 1; j <= m; ++j)
        {
            if (b[j - 1] == '1')
                continue;
            if (a[i][j - 1] == '1')
                v[n + j].push_back(i);
            else
                v[i].push_back(n + j);
        }
    }
    int ans = N;
    for (int s = 1; s <= n + m; ++s)
    {
        queue<int> q;
        fill(d, d + n + m + 1, -1);
        q.push(s);
        d[s] = 0;
        while (!q.empty())
        {
            int x = q.front();
            q.pop();
            for (int y : v[x])
            {
                if (y == s)
                    ans = min(ans, d[x] + 1);
                if (d[y] != -1)
                    continue;
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    cout << (ans == N ? -1 : ans);
}
