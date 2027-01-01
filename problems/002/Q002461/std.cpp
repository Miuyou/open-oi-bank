#include <bits/stdc++.h>
using namespace std;
long long cost[200005], sum[200005];

int main()
{
    int n, m, q;
    string mode;
    cin >> n >> m >> q >> mode;
    long long total = 0;
    while (m--)
    {
        int i, s;
        cin >> i >> s;
        total += s;
        if (mode[i - 1] == 'R')
            cost[i] += s;
    }
    sort(cost + 1, cost + n + 1, greater<long long>());
    for (int i = 1; i <= n; ++i)
        sum[i] = sum[i - 1] + cost[i];
    while (q--)
    {
        int k;
        cin >> k;
        cout << total - sum[k] << '\n';
    }
}
