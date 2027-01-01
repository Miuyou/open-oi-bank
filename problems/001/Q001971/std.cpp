#include <bits/stdc++.h>
using namespace std;
const int N = 2000000 + 10;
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
int a[5010];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v = max(v, a[i]);
    }
    sieve(2 * v);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (a[i] <= a[j])
                continue;
            if (bad[a[i] + a[j]])
            {
                cout << -1;
                return 0;
            }
            ++cnt;
        }
    }
    cout << cnt;
}
