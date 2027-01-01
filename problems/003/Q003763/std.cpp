#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int tr[N][2], a[N];
long long pre[N], sum[N];
int main()
{
    int m, x;
    long long k, ans = 0;
    cin >> m >> x >> k;
    for (int i = 1; i <= m; ++i)
        cin >> tr[i][0] >> tr[i][1] >> a[i];
    string s;
    cin >> s;
    long long t = 0;
    while (t < k)
    {
        if (pre[x])
        {
            long long len = t + 1 - pre[x], cnt = (k - t) / len;
            ans += cnt * (ans - sum[x]);
            t += cnt * len;
            if (t == k)
                break;
        }
        pre[x] = t + 1;
        sum[x] = ans;
        for (char c : s)
        {
            x = tr[x][c - '0'];
            ans += a[x];
        }
        t++;
    }
    cout << ans << " " << x;
}
