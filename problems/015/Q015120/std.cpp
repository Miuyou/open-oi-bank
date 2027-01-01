#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], y[N], c[N];
map<int, array<int, 3>> row, col;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i] >> c[i];
        ++row[y[i]][c[i]];
        ++col[x[i]][c[i]];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a = (c[i] + 1) % 3, b = (c[i] + 2) % 3;
        auto &r = row[y[i]];
        auto &s = col[x[i]];
        ans += 1LL * r[a] * s[b] + 1LL * r[b] * s[a];
    }
    cout << ans;
}
