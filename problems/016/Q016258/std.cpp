#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, c[N], v[N], last[N], ver[N], l[N], r[N];
void scan(int start, int d, int f[])
{
    fill(last + 1, last + n + 1, 0);
    int cnt = 1;
    for (int i = start; i >= 1 && i <= n; i += d)
    {
        int x = c[i];
        if (last[x] == cnt && ver[x] != v[i])
            ++cnt;
        last[x] = cnt;
        ver[x] = v[i];
        f[i] = cnt;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> v[i];
    scan(1, 1, l);
    scan(n, -1, r);
    int ans = 0;
    for (int i = 1; i < n; ++i)
        ans += (l[i] + r[i + 1] == l[n]);
    cout << l[n] << " " << ans;
}
