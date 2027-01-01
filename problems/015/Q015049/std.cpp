#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int team[N], base[N], ans[N], cnt[3], s[3];
void advanceTime(int d)
{
    if (cnt[1] < cnt[2])
        s[1] += d;
    if (cnt[2] < cnt[1])
        s[2] += d;
}
int main()
{
    int n, m, T, last = 0;
    cin >> n >> m >> T;
    cnt[0] = n;
    while (m--)
    {
        int t, x, c;
        cin >> t >> x >> c;
        advanceTime(t - last);
        last = t;
        ans[x] += s[team[x]] - base[x];
        --cnt[team[x]];
        ++cnt[c];
        team[x] = c;
        base[x] = s[c];
    }
    advanceTime(T - last);
    for (int i = 1; i <= n; ++i)
    {
        ans[i] += s[team[i]] - base[i];
        cout << ans[i] << (i == n ? '\n' : ' ');
    }
}
