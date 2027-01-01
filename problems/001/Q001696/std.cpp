#include <bits/stdc++.h>
using namespace std;
const int N = 51010;
int pre[N];
char last[N];
queue<int> q;
int main()
{
    int n, s;
    cin >> n >> s;
    fill(pre, pre + n * (s + 1), -2);
    pre[0] = -1;
    q.push(0);
    while (!q.empty() && pre[n * s] == -2)
    {
        int u = q.front();
        q.pop();
        int r = u % n, t = u / n;
        for (int x = (u == 0); x <= 9 && x + t <= s; ++x)
        {
            int v = (t + x) * n + (r * 10 + x) % n;
            if (pre[v] != -2)
                continue;
            pre[v] = u;
            last[v] = '0' + x;
            q.push(v);
        }
    }
    if (pre[n * s] == -2)
    {
        cout << -1;
        return 0;
    }
    string ans;
    for (int v = n * s; v; v = pre[v])
        ans += last[v];
    reverse(ans.begin(), ans.end());
    cout << ans;
}
