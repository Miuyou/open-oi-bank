#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 1000000007;
int d[N], cnt[N];
queue<int> q;
int main()
{
    int n, t, m;
    cin >> n >> t >> m;
    fill(d, d + n + 1, -1);
    d[t] = 0;
    cnt[t] = 1;
    q.push(t);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : {x - 1, x * 2, x * 2 + 1})
        {
            if (y < 0 || y > n)
                continue;
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
            if (d[y] == d[x] + 1)
                cnt[y] = (cnt[y] + cnt[x]) % mod;
        }
    }
    while (m--)
    {
        int x;
        scanf("%d", &x);
        printf("%d %d\n", d[x], cnt[x]);
    }
}
