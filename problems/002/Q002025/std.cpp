#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], m, best = -1;
long long cnt;
void update(int j, int y)
{
    int v = (a[j] + y) % m;
    long long c = upper_bound(a + 1, a + j, y) - lower_bound(a + 1, a + j, y);
    if (v > best)
    {
        best = v;
        cnt = c;
    }
    else if (v == best)
        cnt += c;
}
int main()
{
    int n;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        a[i] = (x % m + m) % m;
    }
    sort(a + 1, a + n + 1);
    for (int j = 2; j <= n; ++j)
    {
        int k = lower_bound(a + 1, a + j, m - a[j]) - a;
        if (k > 1)
            update(j, a[k - 1]);
        if (k < j)
            update(j, a[j - 1]);
    }
    cout << best << ' ' << cnt;
}
