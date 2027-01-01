#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
int a[N][12], w[12], m;
deque<int> q[12];
ll cost()
{
    ll ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        if (!q[j].empty())
            ans += 1LL * w[j] * a[q[j].front()][j];
    }
    return ans;
}
int main()
{
    int n;
    ll b;
    cin >> n >> m >> b;
    for (int j = 1; j <= m; ++j)
        cin >> w[j];
    int l = 1, L = 0, R = 0, len = 0;
    ll best = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            scanf("%d", &a[i][j]);
            while (!q[j].empty() && a[q[j].back()][j] <= a[i][j])
                q[j].pop_back();
            q[j].push_back(i);
        }
        while (cost() > b)
        {
            for (int j = 1; j <= m; ++j)
                if (q[j].front() == l)
                    q[j].pop_front();
            l++;
        }
        if (l > i)
            continue;
        ll v = cost();
        if (i - l + 1 > len || (i - l + 1 == len && v < best))
        {
            L = l;
            R = i;
            len = R - L + 1;
            best = v;
        }
    }
    cout << L << " " << R << " " << best;
}
