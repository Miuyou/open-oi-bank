#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int M = 1000000;
bool bad[M + 1];
int cnt[M + 1];
ll sum[M + 1];
int main()
{
    vector<int> primes;
    for (int i = 2; i <= M; ++i)
    {
        if (bad[i])
            continue;
        primes.push_back(i);
        if (i > M / i)
            continue;
        for (int j = i * i; j <= M; j += i)
            bad[j] = true;
    }
    for (int i = 0; i < (int)primes.size(); ++i)
    {
        int p = primes[i];
        if (p > M / p)
            break;
        for (int j = i + 1; j < (int)primes.size(); ++j)
        {
            int q = primes[j];
            if (q > M / p)
                break;
            cnt[p * q] = 1;
            sum[p * q] = q - p;
        }
    }
    for (int i = 1; i <= M; ++i)
    {
        cnt[i] += cnt[i - 1];
        sum[i] += sum[i - 1];
    }
    int q;
    cin >> q;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << cnt[r] - cnt[l - 1] << " " << sum[r] - sum[l - 1] << "\n";
    }
}
