#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], b[N * 2];
vector<int> v[N];
int deg[N];
queue<int> q;
int main()
{
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        total += a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        deg[x]++;
        deg[y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        for (int y : v[x])
        {
            if (!deg[y])
                continue;
            a[y] += a[x];
            if (--deg[y] == 1)
                q.push(y);
        }
    }
    int s = 1, k = 0;
    while (!deg[s])
        s++;
    int x = s, pre = 0;
    do
    {
        b[++k] = a[x];
        for (int y : v[x])
        {
            if (!deg[y] || y == pre)
                continue;
            pre = x;
            x = y;
            break;
        }
    } while (x != s);
    for (int i = 1; i <= k; ++i)
        b[i + k] = b[i];
    long long sum = 0, ans = total;
    int r = 0;
    for (int l = 1; l <= k; ++l)
    {
        if (r < l)
            sum += b[++r];
        while (r < l + k - 2 && 2 * sum < total)
            sum += b[++r];
        ans = min(ans, abs(total - 2 * sum));
        if (r > l)
            ans = min(ans, abs(total - 2 * (sum - b[r])));
        sum -= b[l];
    }
    cout << ans;
}
