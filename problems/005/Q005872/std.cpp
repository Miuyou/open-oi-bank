#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
int n, k, a[N], b[N], s, ans, cost;
void work(int d)
{
    if (d <= ans)
        return;
    int t = 0;
    for (int i = 1; i <= n; ++i)
    {
        b[i] = a[i] % d;
        t += b[i];
    }
    sort(b + 1, b + n + 1);
    int c = 0;
    for (int i = 1; i <= n - t / d; ++i)
        c += b[i];
    if (c <= k)
    {
        ans = d;
        cost = c;
    }
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    for (int i = 1; i <= s / i; ++i)
        if (s % i == 0)
        {
            work(i);
            work(s / i);
        }
    cout << ans << " " << cost;
}
