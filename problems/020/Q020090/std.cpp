#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], d[N], e[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        if (x < y)
            swap(x, y);
        if (x - y >= 3)
            ++c[x];
        else if (x - y == 2)
            ++d[x];
        else if (x - y == 1)
            ++e[x];
    }
    int s = 0, best = INT_MIN, cnt = 0, ans = -1;
    long long ways = 0;
    for (int b = 2; b <= m; ++b)
    {
        int v = c[b] - s;
        if (v > best)
        {
            best = v;
            cnt = 0;
        }
        if (v == best)
            ++cnt;
        s += d[b];
        int score = best + s + e[b];
        if (score > ans)
        {
            ans = score;
            ways = 0;
        }
        if (score == ans)
            ways += cnt;
    }
    cout << ans << " " << ways << "\n";
}
