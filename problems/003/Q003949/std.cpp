#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 1000000007;
struct point
{
    int x, y, id;
    bool operator<(const point &b) const
    {
        if (y != b.y)
            return y < b.y;
        return x < b.x;
    }
} p[N];
long long a[N], b[N];
int n;
void calc(long long f[])
{
    sort(p, p + n);
    for (int l = 0, r; l < n; l = r)
    {
        r = l;
        long long sum = 0, pre = 0;
        while (r < n && p[r].y == p[l].y)
            sum += p[r++].x;
        for (int i = l; i < r; ++i)
        {
            long long x = p[i].x;
            long long left = x * (i - l) - pre;
            long long right = sum - pre - x - x * (r - i - 1);
            f[p[i].id] = (left + right) % mod;
            pre += x;
        }
    }
}
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        scanf("%d%d", &p[i].x, &p[i].y);
        p[i].id = i;
    }
    calc(a);
    for (int i = 0; i < n; ++i)
        swap(p[i].x, p[i].y);
    calc(b);
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        ans = (ans + a[i] * b[i]) % mod;
    cout << ans;
}
