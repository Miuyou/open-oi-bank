#include <bits/stdc++.h>
using namespace std;
const int N = 800010;
pair<int, int> e[N];
int k;
void add(int l, int r, int w)
{
    e[++k] = {l, w};
    e[++k] = {r + 1, -w};
}
int main()
{
    int n, m;
    cin >> n >> m;
    e[++k] = {0, 0};
    e[++k] = {m, 0};
    for (int i = 1; i <= n; ++i)
    {
        int d, l, r, w;
        cin >> d >> l >> r >> w;
        int x = (l - d + m) % m, y = (r - d + m) % m;
        if (x <= y)
            add(x, y, w);
        else
        {
            add(x, m - 1, w);
            add(0, y, w);
        }
    }
    sort(e + 1, e + k + 1);
    long long best = LLONG_MIN, s = 0;
    int start = 0, cnt = 0;
    for (int i = 1; i <= k;)
    {
        int u = e[i].first;
        while (i <= k && e[i].first == u)
            s += e[i++].second;
        if (u == m)
            break;
        int v = e[i].first;
        if (s > best)
        {
            best = s;
            start = u;
            cnt = v - u;
        }
        else if (s == best)
            cnt += v - u;
    }
    cout << best << " " << start << " " << cnt;
}
