#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int w[N], first[N], other[N * 2];
long long sum[N * 2];
int main()
{
    int n, q;
    cin >> n >> q;
    int len = 2 * (n - 1);
    for (int i = 1; i < n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= len; ++i)
    {
        int x;
        scanf("%d", &x);
        if (first[x])
        {
            other[first[x]] = i;
            other[i] = first[x];
        }
        else
            first[x] = i;
        sum[i] = sum[i - 1] + w[x];
    }
    while (q--)
    {
        int t;
        scanf("%d", &t);
        int u = other[t];
        int m = u - t - 1;
        long long cost = sum[u - 1] - sum[t];
        if (u < t)
        {
            m += len;
            cost += sum[len];
        }
        printf("%d %lld\n", m / 2 + 1, cost / 2);
    }
}
