#include <bits/stdc++.h>
using namespace std;
int cnt[200005];
long long sum[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int k, d;
        cin >> k >> d;
        ++cnt[k - d];
        --cnt[k + 1];
        sum[k - d] += i;
        sum[k + 1] -= i;
    }
    for (int i = 1; i <= m; ++i)
    {
        cnt[i] += cnt[i - 1];
        sum[i] += sum[i - 1];
    }
    while (q--)
    {
        int x;
        cin >> x;
        if (cnt[x] > 1)
            cout << -1 << ' ';
        else
            cout << sum[x] << ' ';
    }
}
