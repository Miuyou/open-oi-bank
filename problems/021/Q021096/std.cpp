#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Group
{
    long long w, c;
} a[N];
long long s[N], b[N], f[N];
bool cmp(Group x, Group y)
{
    return x.w + x.c < y.w + y.c;
}
Group read()
{
    int k;
    cin >> k;
    for (int j = 1; j <= k; ++j)
    {
        int w, c;
        cin >> w >> c;
        s[j] = s[j - 1] + w;
        b[j] = c - s[j - 1];
    }
    f[k] = b[k];
    for (int j = k - 1; j >= 1; --j)
        f[j] = min(f[j + 1], b[j]);
    long long best = f[1], mn = b[1];
    for (int j = 2; j <= k; ++j)
    {
        best = max(best, min(f[j], mn - s[k]) + s[j - 1]);
        mn = min(mn, b[j]);
    }
    return {s[k], best};
}
int main()
{
    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
        a[i] = read();
    sort(a + 1, a + m + 1, cmp);
    long long sum = 0, ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        ans = max(ans, sum - a[i].c);
        sum += a[i].w;
    }
    cout << ans << "\n";
}
