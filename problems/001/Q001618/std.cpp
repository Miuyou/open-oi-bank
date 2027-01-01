#include <bits/stdc++.h>
using namespace std;
struct box
{
    long long w, s;
} a[200010];
bool cmp(box x, box y)
{
    return x.w + x.s < y.w + y.s;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &a[i].w, &a[i].s);
    sort(a + 1, a + n + 1, cmp);
    long long total = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = max(ans, total - a[i].s);
        total += a[i].w;
    }
    cout << ans;
}
