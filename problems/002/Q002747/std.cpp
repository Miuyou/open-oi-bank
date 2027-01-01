#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int n, d[N], b[N];
char a[N];
int work(int c)
{
    queue<int> q[2];
    for (int i = 1; i <= n; ++i)
    {
        b[i] = d[i];
        if (!b[i])
            q[a[i] == 'R'].push(i);
    }
    int cnt = 0, ans = 0;
    while (cnt < n)
    {
        if (q[c].empty())
        {
            c ^= 1;
            if (q[c].empty())
                return -1;
            if (cnt)
                ans++;
        }
        int x = q[c].front();
        q[c].pop();
        cnt++;
        for (auto y : v[x])
        {
            b[y]--;
            if (!b[y])
                q[a[y] == 'R'].push(y);
        }
    }
    return ans;
}
int main()
{
    int m;
    cin >> n >> m >> (a + 1);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    int x = work(0), y = work(1);
    cout << min(x, y);
}
