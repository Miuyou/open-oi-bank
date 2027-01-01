#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, l, r, a[N], q[N];
long long s[N];
bool check(int x)
{
    int h = 1, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        s[i] = s[i - 1] + a[i] - x;
        if (i < l)
            continue;
        while (h <= t && q[h] < i - r)
            h++;
        while (h <= t && s[q[t]] >= s[i - l])
            t--;
        q[++t] = i - l;
        if (s[i] >= s[q[h]])
            return 1;
    }
    return 0;
}
int main()
{
    cin >> n >> l >> r;
    int x = 1000000000, y = -1000000000;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        x = min(x, a[i]);
        y = max(y, a[i]);
    }
    while (x < y)
    {
        int mid = x + (y - x + 1) / 2;
        if (check(mid))
            x = mid;
        else
            y = mid - 1;
    }
    cout << x;
}
