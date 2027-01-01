#include <bits/stdc++.h>
using namespace std;
const int N = 25;
int n, c[N];
long long fac[N];
long long ways(int m)
{
    long long ans = fac[m];
    for (int i = 1; i <= n; ++i)
        ans /= fac[c[i]];
    return ans;
}
int main()
{
    long long k;
    cin >> n >> k;
    fac[0] = 1;
    for (int i = 1; i <= n - 2; ++i)
        fac[i] = fac[i - 1] * i;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        --c[i];
    }
    if (k > ways(n - 2))
    {
        cout << "NO";
        return 0;
    }
    for (int i = n - 2; i >= 1; --i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (!c[j])
                continue;
            --c[j];
            long long cnt = ways(i - 1);
            if (k <= cnt)
            {
                cout << j << " ";
                break;
            }
            k -= cnt;
            ++c[j];
        }
    }
}
