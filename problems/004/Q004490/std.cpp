#include <bits/stdc++.h>
using namespace std;
long long save[200010];
int main()
{
    int n, q;
    long long m;
    cin >> n >> q >> m;
    long long cost = 0;
    while (q--)
    {
        int x, d;
        cin >> x >> d;
        int t = (n - x) / d;
        save[d] += t;
        cost += t + 1;
    }
    long long ans = cost;
    int pos = 0;
    for (int i = 1; i <= n && 1LL * i * n <= m; ++i)
    {
        cost += n - save[i];
        if (cost < ans)
            ans = cost, pos = i;
    }
    cout << ans << " " << pos;
}
