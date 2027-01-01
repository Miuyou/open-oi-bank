#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], w[N], s[N];
int main()
{
    int n, m;
    long long b, sum = 0;
    cin >> n >> m >> b;
    for (int j = 1; j <= m; ++j)
        cin >> c[j] >> w[j];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int ans = 0, cnt = 0, l = 1;
    for (int r = 1; r <= n; ++r)
    {
        int x = a[r];
        if (s[x] % c[x] == 0)
            sum += w[x];
        ++s[x];
        while (sum > b)
        {
            int y = a[l++];
            --s[y];
            if (s[y] % c[y] == 0)
                sum -= w[y];
        }
        int h = r - l + 1;
        if (!h)
            continue;
        if (h > ans)
        {
            ans = h;
            cnt = 1;
        }
        else if (h == ans)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
