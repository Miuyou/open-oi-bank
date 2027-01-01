#include <bits/stdc++.h>
using namespace std;
const int N = 3005;
const int mod = 1000000007;
struct Node
{
    int len, cnt;
} f[N], g[N];
int a[N];
void update(Node &x, Node y)
{
    if (y.len > x.len)
        x = y;
    else if (y.len == x.len)
        x.cnt = (x.cnt + y.cnt) % mod;
}
int main()
{
    int n, d;
    cin >> n >> d;
    Node ans = {0, 0};
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = g[i] = {1, 1};
        for (int j = 1; j < i; ++j)
        {
            if (a[i] - a[j] >= d)
                update(f[i], {g[j].len + 1, g[j].cnt});
            if (a[j] - a[i] >= d)
                update(g[i], {f[j].len + 1, f[j].cnt});
        }
        update(ans, f[i]);
        update(ans, g[i]);
    }
    if (ans.len == 1)
        ans.cnt = n;
    cout << ans.len << " " << ans.cnt;
}
