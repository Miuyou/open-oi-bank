#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
bool bad[N];
int a[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long best = -(1LL << 60), cnt = 0;
    int h = n / k;
    for (int p = 2; p <= h; ++p)
    {
        if (bad[p])
            continue;
        if (p <= h / p)
        {
            for (int j = p * p; j <= h; j += p)
                bad[j] = true;
        }
        long long sum = 0;
        for (int j = p; j <= n; j += p)
        {
            sum += a[j];
            if (j > p * k)
                sum -= a[j - p * k];
            if (j < p * k)
                continue;
            if (sum > best)
                best = sum, cnt = 1;
            else if (sum == best)
                ++cnt;
        }
    }
    if (!cnt)
        best = 0;
    cout << best << " " << cnt;
}
