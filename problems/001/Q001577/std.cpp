#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, t[N], pos[N];
long long k, s[N], v[N];
void add(int x)
{
    for (; x <= m; x += x & -x)
        t[x]++;
}
int sum(int x)
{
    int ans = 0;
    for (; x; x -= x & -x)
        ans += t[x];
    return ans;
}
bool check(long long x)
{
    fill(t + 1, t + m + 1, 0);
    add(pos[0]);
    long long cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p = lower_bound(v + 1, v + m + 1, s[i] - x) - v;
        cnt += i - sum(p - 1);
        if (cnt >= k)
            return true;
        add(pos[i]);
    }
    return false;
}
int main()
{
    cin >> n >> k;
    long long r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        r += abs(x);
        s[i] = s[i - 1] + x;
        v[i] = s[i];
    }
    v[n + 1] = 0;
    sort(v + 1, v + n + 2);
    m = unique(v + 1, v + n + 2) - v - 1;
    for (int i = 0; i <= n; ++i)
        pos[i] = lower_bound(v + 1, v + m + 1, s[i]) - v;
    long long l = -r;
    while (l < r)
    {
        long long mid = l + (r - l) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
