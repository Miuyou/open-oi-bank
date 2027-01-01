#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int d[2][N], a[30], m;
queue<int> q[2];
int read()
{
    string s;
    cin >> s;
    int t = 0;
    for (char c : s)
        t = t * 2 + c - '0';
    return t;
}
int expand(int k)
{
    int ans = N;
    for (int i = q[k].size(); i; --i)
    {
        int x = q[k].front();
        q[k].pop();
        for (int j = 1; j <= m; ++j)
        {
            int y = x ^ a[j];
            if (d[k][y] != -1)
                continue;
            d[k][y] = d[k][x] + 1;
            q[k].push(y);
            if (d[k ^ 1][y] != -1)
                ans = min(ans, d[k][y] + d[k ^ 1][y]);
        }
    }
    return ans;
}
int main()
{
    int n;
    cin >> n >> m;
    int s = read(), t = read();
    for (int i = 1; i <= m; ++i)
        a[i] = read();
    if (s == t)
    {
        cout << 0;
        return 0;
    }
    fill(d[0], d[0] + (1 << n), -1);
    fill(d[1], d[1] + (1 << n), -1);
    q[0].push(s);
    q[1].push(t);
    d[0][s] = d[1][t] = 0;
    int ans = N, k = 0;
    while (ans == N && !q[0].empty() && !q[1].empty())
    {
        ans = expand(k);
        k ^= 1;
    }
    cout << (ans == N ? -1 : ans);
}
