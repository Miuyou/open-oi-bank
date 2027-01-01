#include <bits/stdc++.h>
using namespace std;
int cnt[500010][3];
long long ans[3];
int id(char c)
{
    if (c == 'R')
        return 0;
    return c == 'G' ? 1 : 2;
}
int main()
{
    string a, b;
    int x, y;
    cin >> a >> b >> x >> y;
    int n = a.size(), m = b.size(), g = gcd(n, m);
    for (int j = 0; j < m; ++j)
        ++cnt[j % g][id(b[(j + y - 1) % m])];
    for (int i = 0; i < n; ++i)
    {
        int c = id(a[(i + x - 1) % n]);
        ans[c] += cnt[i % g][c];
    }
    cout << ans[0] << " " << ans[1] << " " << ans[2];
}
