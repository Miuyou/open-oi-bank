#include <bits/stdc++.h>
using namespace std;
const int N = 805;
int tr[N][2], a[N], pre[N * N];
char ch[N * N];
queue<int> q;
int main()
{
    int m, x, y;
    cin >> m >> x >> y;
    for (int i = 1; i <= m; ++i)
        cin >> tr[i][0] >> tr[i][1] >> a[i];
    int st = x * N + y;
    pre[st] = -1;
    q.push(st);
    while (!q.empty())
    {
        int t = q.front();
        q.pop();
        x = t / N;
        y = t % N;
        if (a[x] != a[y])
        {
            string s;
            while (t != st)
            {
                s += ch[t];
                t = pre[t];
            }
            reverse(s.begin(), s.end());
            if (s.empty())
                cout << "EMPTY";
            else
                cout << s;
            return 0;
        }
        for (int i = 0; i < 2; ++i)
        {
            int u = tr[x][i] * N + tr[y][i];
            if (pre[u])
                continue;
            pre[u] = t;
            ch[u] = '0' + i;
            q.push(u);
        }
    }
    cout << "NONE";
}
