#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int cnt[N];
long long pos[N];
int main()
{
    int n, k;
    cin >> n >> k;
    sieve(n);
    int s = 0;
    long long num = 0, len = 0;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (!bad[i])
            ++s;
        if (s >= k)
        {
            num += cnt[s - k];
            len += 1LL * cnt[s - k] * i - pos[s - k];
        }
        ++cnt[s];
        pos[s] += i;
    }
    cout << num << ' ' << len;
}
