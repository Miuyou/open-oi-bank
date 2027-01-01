#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, m, d[N], s[N];
vector<int> v[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    memset(d, -1, sizeof(d));
    d[1] = 0;
    s[1] = 1;
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
        {
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
            if (d[y] == d[x] + 1)
                s[y] = (s[y] + s[x]) % mod;
        }
    }
    cout << d[n] << " " << s[n];
}
