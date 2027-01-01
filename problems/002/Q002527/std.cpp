#include <bits/stdc++.h>
using namespace std;
int cnt[61];
int main()
{
    long long n;
    int k, m = 0;
    cin >> n >> k;
    for (int i = 0; i < 60; ++i)
    {
        cnt[i] = n >> i & 1;
        m += cnt[i];
    }
    if (k < m || k > n)
    {
        cout << -1;
        return 0;
    }
    for (int i = 59; i >= 1; --i)
    {
        int v = min(k - m, cnt[i]);
        cnt[i] -= v;
        cnt[i - 1] += 2 * v;
        m += v;
    }
    int j = 59;
    while (!cnt[j])
        j--;
    cout << (1LL << j) << "\n";
    for (int i = 0; i <= j; ++i)
        for (int t = 0; t < cnt[i]; ++t)
            printf("%lld%c", 1LL << i, --m ? ' ' : '\n');
}
