#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int phi[N], cnt[N];
long long sum[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        phi[i] = i;
    for (int i = 2; i <= n; ++i)
    {
        if (phi[i] != i)
            continue;
        for (int j = i; j <= n; j += i)
            phi[j] -= phi[j] / i;
    }
    for (int i = 1; i <= n; ++i)
    {
        cnt[i] = cnt[i - 1];
        sum[i] = sum[i - 1];
        if (n % i == 0)
        {
            cnt[i] += phi[i];
            sum[i] += 1LL * i * phi[i];
        }
    }
    while (q--)
    {
        long long k;
        cin >> k;
        int h = min(k, 1LL * n);
        cout << sum[h] + 1LL * h * (n - cnt[h]) << "\n";
    }
}
