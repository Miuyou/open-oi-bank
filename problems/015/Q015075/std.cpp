#include <bits/stdc++.h>
using namespace std;
long long a[200010];
void add(int l, int r, int w)
{
    a[l] += w;
    a[r + 1] -= w;
}
int main()
{
    int n, m;
    cin >> n >> m;
    long long sum = 0;
    while (m--)
    {
        int x, d, w;
        long long t;
        cin >> x >> d >> t >> w;
        sum += t / n * w;
        int r = t % n;
        if (!r)
            continue;
        int l = d == 1 ? x : x - r + 1;
        if (l < 1)
            l += n;
        int u = l + r - 1;
        if (u <= n)
            add(l, u, w);
        else
        {
            add(l, n, w);
            add(1, u - n, w);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        sum += a[i];
        cout << sum << (i == n ? '\n' : ' ');
    }
}
